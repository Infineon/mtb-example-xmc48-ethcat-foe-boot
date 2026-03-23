/******************************************************************************
* Software License Agreement
*
* Copyright (c) 2016, Infineon Technologies AG
* All rights reserved.
*
* Redistribution and use in source and binary forms, with or without
* modification, are permitted provided that the following conditions are met:
*
* Redistributions of source code must retain the above copyright notice,
* this list of conditions and the following disclaimer.
*
* Redistributions in binary form must reproduce the above copyright notice,
* this list of conditions and the following disclaimer in the documentation
* and/or other materials provided with the distribution.
*
* Neither the name of the copyright holders nor the names of its contributors
* may be used to endorse or promote products derived from this software
* without specific prior written permission

* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
* AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
* ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
* LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
* CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
* SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
* INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
* CONTRACT, STRICT LIABILITY,OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
* ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*
*
*****************************************************************************/

/****************************************************************
* HEADER FILES
***************************************************************/
#include "flashprog.h"
#include "ecatfoe.h"
#include "foeappl.h"
#include "md5.h"
#include <string.h>
#include <ctype.h>

static MD5_CTX  s_md5_ctx;
static uint8_t  s_md5_digest[16];

static uint8_t  s_expected_md5[16];
static uint8_t  s_expected_md5_valid = 0;

/* Set this to the MD5 of the .bin you intend to download (32 ASCII hex chars, no newline) */
static const char EXPECT_MD5_ASCII[32] = "e4be8f4ce045158553577b16a43f82b0";

/* Parse 32 ASCII hex chars (no newline) into 16 bytes. Returns 1 on success, 0 on failure. */
static int ascii_hex32_to_bytes16(const uint8_t* ascii, uint8_t out16[16])
{
  for (int i = 0; i < 16; ++i)
  {
    uint8_t c0 = (uint8_t)toupper(ascii[2*i + 0]);
    uint8_t c1 = (uint8_t)toupper(ascii[2*i + 1]);
    if (!isxdigit(c0) || !isxdigit(c1))
      return 0;
    uint8_t v0 = (c0 <= '9') ? (c0 - '0') : (10u + (c0 - 'A'));
    uint8_t v1 = (c1 <= '9') ? (c1 - '0') : (10u + (c1 - 'A'));
    out16[i] = (uint8_t)((v0 << 4) | v1);
  }
  return 1;
}

/****************************************************************
* MACROS AND DEFINES
***************************************************************/
#define START_BACKUP_PARTITION (void*)0x0C100000           /* Start address of backup partition in the upper 1MByte */
#define MAX_SIZE               (1024 * 1024 - 128 * 1024)  /* 1st 64KByte occupied by bootlader
                                                            * 2nd 64kByte occupied by EetherCAT EEPROM */
#define METAINFO_OFFSET        (1024 * 1024 - 256)         /* store file size as meta-info in last page of backup partition */

/****************************************************************
* LOCAL DATA
***************************************************************/
static uint32_t meta_page[64];
static uint8_t g_firmware_download_started=0;
static uint8_t g_firmware_download_finished=0;

/****************************************************************
* API PROTOTYPES
***************************************************************/

void FWUPDATE_StartDownload(void)
{
  g_firmware_download_started = 1;

  FLASHPROG_Init(START_BACKUP_PARTITION, MAX_SIZE, FLASH_OPT_NO_ERASE, FLASH_OPT_CHECK);

  MD5_Init(&s_md5_ctx);

  /* Parse the compiled-in expected MD5 (ASCII) into raw 16 bytes */
  s_expected_md5_valid = (uint8_t)ascii_hex32_to_bytes16((const uint8_t*)EXPECT_MD5_ASCII, s_expected_md5);
}

void FWUPDATE_StateTransitionInit(void)
{
  /* If download started before, it is finished now
   * --> issue system reset  from process_app
   * to update firmware and/or cleanup flash
   */
      if (g_firmware_download_started == 1U)
      {
        g_firmware_download_finished = 1U;
      }
}

uint8_t FWUPDATE_GetDownloadFinished(void)
{
    return g_firmware_download_finished;
}

uint16_t FWUPDATE_Data(uint16_t *pdata, uint16_t size)
{
  /* Program received chunk to flash (backup partition) */
  switch (FLASHPROG_Data((void*)pdata, (uint32_t)size))
  {
    case FLASH_FULL_ERROR: return ECAT_FOE_ERRCODE_DISKFULL;
    case FLASH_PROG_ERROR: return ECAT_FOE_ERRCODE_PROGERROR;
    default: break;
  }

  /* Feed this chunk into MD5 (streaming) */
  MD5_Update(&s_md5_ctx, (const uint8_t*)pdata, (size_t)size);

  /* More data will follow? */
  if (size == (u16ReceiveMbxSize - MBX_HEADER_SIZE - FOE_HEADER_SIZE))
  {
    return 0;
  }

  /* Last part of the file received */
  FLASHPROG_Close();

  /* Validate CRC32 of the stored image (includes trailing 4-byte CRC) */
  if (FLASHPROG_CRC32_check(START_BACKUP_PARTITION, FLASHPROG_Bytes_written()) == FLASH_CRC_ERROR)
  {
    return ECAT_FOE_ERRCODE_INVALID_CHECKSUM;
  }

  /* Finalize MD5 for the complete file */
  MD5_Final(s_md5_digest, &s_md5_ctx);

  /* If an expected MD5 was compiled in and parsed, compare */
  if (s_expected_md5_valid)
  {
    if (memcmp(s_md5_digest, s_expected_md5, 16U) != 0)
    {
      return ECAT_FOE_ERRCODE_INVALID_CHECKSUM;
    }
  }

  /* Prepare METAINFO page (256 bytes = 64 words) */
  for (uint32_t i = 0; i < (XMC_FLASH_BYTES_PER_PAGE / 4U); i++)
  {
    meta_page[i] = 0;
  }

  /* Store MD5 and size for bootloader/audit */
  memcpy(((uint8_t*)meta_page) + (59U * 4U), s_md5_digest, 16U); /* words 59..62 */
  meta_page[63] = FLASHPROG_Bytes_written();                    /* size in bytes */

  /* Program METAINFO page (no erase here to avoid FoE timeout) */
  FLASHPROG_Init((uint32_t*)((uint8_t*)START_BACKUP_PARTITION + METAINFO_OFFSET),
                 XMC_FLASH_BYTES_PER_PAGE, FLASH_OPT_NO_ERASE, FLASH_OPT_CHECK);

  switch ( FLASHPROG_Data((void*)meta_page, (uint32_t)256U) )
  {
    case FLASH_FULL_ERROR: return ECAT_FOE_ERRCODE_DISKFULL;
    case FLASH_PROG_ERROR: return ECAT_FOE_ERRCODE_PROGERROR;
    default: break;
  }

  FLASHPROG_Close();
  return FOE_ACKFINISHED;
}
