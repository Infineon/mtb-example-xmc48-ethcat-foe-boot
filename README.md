# XMC4800 Firmware Update over EtherCAT

This code example demonstrates the implementation of a firmware update over EtherCAT (FoE) using the Beckhoff Slave Stack Code (SSC) Tool for XMC4800 Relax EtherCAT Kit.

[View this README on GitHub.](https://github.com/Infineon/mtb-example-xmc48-ethcat-foe-boot/blob/master/README.md)

[Provide feedback on this code example.](https://cypress.co1.qualtrics.com/jfe/form/SV_1NTns53sK2yiljn?Q_EED=eyJVbmlxdWUgRG9jIElkIjoiQ0UyNDE3MzQiLCJTcGVjIE51bWJlciI6IjAwMi00MTczNCIsIkRvYyBUaXRsZSI6IlhNQzQ4MDAgRXRoZXJDQVQgU1NDIiwicmlkIjoic2lsc3VlcHVlcmJlcmtheSIsIkRvYyB2ZXJzaW9uIjoiMS4wLjAiLCJEb2MgTGFuZ3VhZ2UiOiJFbmdsaXNoIiwiRG9jIERpdmlzaW9uIjoiTUNEIiwiRG9jIEJVIjoiSUNXIiwiRG9jIEZhbWlseSI6IlBTT0MifQ==)


## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.5 or later (tested with v3.5)
- Board support package (BSP) minimum required version: 1.0.0
- [SEGGER J-Link software](https://www.segger.com/downloads/jlink/#J-LinkSoftwareAndDocumentationPack)
- [SSC Tool v5.13](https://www.ethercat.org/en/downloads/downloads_01DCC32A10294F2EA866F7E46FB0285F.htm)
- [TwinCAT 3.1](https://www.beckhoff.com/en-en/support/download-finder/search-result/?c-1=26782567) (tested with v3.1.4024)
- Programming language: C
- Associated parts: [XMC4800 MCU](https://www.infineon.com/cms/en/product/microcontroller/32-bit-industrial-microcontroller-based-on-arm-cortex-m/32-bit-xmc4000-industrial-microcontroller-arm-cortex-m4/xmc4800)


## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v11.3.1 (`GCC_ARM`) – Default value of `TOOLCHAIN`


## Supported kits (make variable 'TARGET')

- [XMC4800 Relax EtherCAT Kit](https://www.infineon.com/cms/en/product/evaluation-boards/kit_xmc48_rlx_ecat_v2.1/) (`KIT_XMC48_RLX_ECAT_V2.1`) – Default value of `TARGET`


## Hardware setup

Connect the Micro-USB cable to debug connector (X101) and a LAN cable from your master device to the IN port (X100) of the XMC4800 kit as shown in **Figure 1**. See the kit user guide to ensure that the board is configured correctly. 

**Figure 1. Kit setup**

<img src="images/xmc48.png" width="500" height="270">


## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package. Tools package v3.5 is needed to run this code example.

This code example uses ModusToolbox&trade; Device Configurator's EtherCAT personality, which is pre-configured in the project. To check the details on how to use the EtherCAT personality for custom applications, see the "HW Configuration in Device Configurator" section of the [EtherCAT API reference manual](https://infineon.github.io/mtb-xmc-ecat/api_reference_manual/html/index.html#section_quick_start).

For TwinCAT 3.1, download the extended Automation Engineering (XAE) tool first, then also download TwinCAT 3.1 Package Manager from Beckhoff's [webpage](https://www.beckhoff.com/en-en/support/download-finder/search-result/?c-1=26782567).


## Using the code example


### Create the project

The ModusToolbox&trade; tools package provides the Project Creator as both a GUI tool and a command line tool.

<details><summary><b>Use Project Creator GUI</b></summary>

1. Open the Project Creator GUI tool

   There are several ways to do this, including launching it from the dashboard or from inside the Eclipse IDE. For more details, see the [Project Creator user guide](https://www.infineon.com/ModusToolboxProjectCreator) (locally available at *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/docs/project-creator.pdf*)

2. On the **Choose Board Support Package (BSP)** page, select a kit supported by this code example. See [Supported kits](#supported-kits-make-variable-target)

   > **Note:** To use this code example for a kit not listed here, you may need to update the source files. If the kit does not have the required resources, the application may not work

3. On the **Select Application** page:

   a. Select the **Application(s) Root Path** and the **Target IDE**

      > **Note:** Depending on how you open the Project Creator tool, these fields may be pre-selected for you

   b. Select this code example from the list by enabling its check box

      > **Note:** You can narrow the list of displayed examples by typing in the filter box

   c. (Optional) Change the suggested **New Application Name** and **New BSP Name**

   d. Click **Create** to complete the application creation process

</details>


<details><summary><b>Use Project Creator CLI</b></summary>

The 'project-creator-cli' tool can be used to create applications from a CLI terminal or from within batch files or shell scripts. This tool is available in the *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/* directory.

Use a CLI terminal to invoke the 'project-creator-cli' tool. On Windows, use the command-line 'modus-shell' program provided in the ModusToolbox&trade; installation instead of a standard Windows command-line application. This shell provides access to all ModusToolbox&trade; tools. You can access it by typing "modus-shell" in the search box in the Windows menu. In Linux and macOS, you can use any terminal application.

The following example clones the "[# XMC4800 Firmware Update over EtherCAT SSC](https://github.com/Infineon/mtb-example-xmc48-ethcat-foe-boot)" application with the desired name "XMC4800FirmwareUpdateoverEtherCATSSC"
" configured for the *KIT_XMC48_RLX_ECAT_V2.1* BSP into the specified working directory, *C:/mtb_projects*:

   ```
   project-creator-cli --board-id KIT_XMC48_RLX_ECAT_V2.1 --app-id mtb-example-xmc48-ethcat-foe-boot --user-app-name XMC4800FirmwareUpdateoverEtherCATSSC --target-dir "C:/mtb_projects"
   ```

The 'project-creator-cli' tool has the following arguments:

Argument | Description | Required/optional
---------|-------------|-----------
`--board-id` | Defined in the <id> field of the [BSP](https://github.com/Infineon?q=bsp-manifest&type=&language=&sort=) manifest | Required
`--app-id`   | Defined in the <id> field of the [CE](https://github.com/Infineon?q=ce-manifest&type=&language=&sort=) manifest | Required
`--target-dir`| Specify the directory in which the application is to be created if you prefer not to use the default current working directory | Optional
`--user-app-name`| Specify the name of the application if you prefer to have a name other than the example's default name | Optional

<br>

> **Note:** The project-creator-cli tool uses the `git clone` and `make getlibs` commands to fetch the repository and import the required libraries. For details, see the "Project creator tools" section of the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at {ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf).

</details>


### Open the project

After the project has been created, you can open it in your preferred development environment.


<details><summary><b>Eclipse IDE</b></summary>

If you opened the Project Creator tool from the included Eclipse IDE, the project will open in Eclipse automatically.

For more details, see the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_ide_user_guide.pdf*).

</details>


<details><summary><b>Visual Studio (VS) Code</b></summary>

Launch VS Code manually, and then open the generated *{project-name}.code-workspace* file located in the project directory.

For more details, see the [Visual Studio Code for ModusToolbox&trade; user guide](https://www.infineon.com/MTBVSCodeUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_vscode_user_guide.pdf*).

</details>


<details><summary><b>Command line</b></summary>

If you prefer to use the CLI, open the appropriate terminal, and navigate to the project directory. On Windows, use the command-line 'modus-shell' program; on Linux and macOS, you can use any terminal application. From there, you can run various `make` commands.

For more details, see the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf*).

</details>


### Boot Modes

After you open the FoE project, check the ZIP folder included in the project. It is the bootloader executable to prepare the XMC4800 to enable the firmware update. Unzip it into the same workspace where you created the FoE project. Then in the Eclipse IDE, go to **File--Import--General/Existing Projects into Workspace**, select root directory and find the location where you unzipped the folder and select it. Make sure that in the Options section you enable **Copy projects into workspace**. This bootloader application includes the utility files to support the flash programming. 

Now, you have two separate executable in your workspace
1. FoE application executable - It executes EtherCAT slave stack and downloads new firmware into backup partition via FoE
2. Bootloader executable - It checks the availability of new firmware inside backup partition. If available, updates application executable with new firmware

Since XMC4800 supports different boot modes, we use the header information inside flash and issue a system reset (via software) to use Alternative Boot Mode (ABM).

**Figure 2. XMC4800 boot modes**

<img src="images/bootmodes.jpg" width="500" height="213">


For this example, following boot modes are used:

Normal boot mode (after system reset) - An application located at the start of the flash is executed.

Alternative boot mode 0 (after system reset) - An application located at a user defined address inside flash is executed. The address is defined inside the "ABM Header". ABM Header must be located at last 32 bytes (0x0C00FEE0) of the first 64 kB physical sector inside flash.

**Figure 3. XMC4800 flash sectors**

<img src="images/flash.jpg" width="400" height="482">


### Flash partitioning

1. Bootloader executable is always executed first after each power on reset. Checks availability of new firmware inside backup buffer. If new firmware is available, it is copied from backup buffer to application executable partition incl. error checks. After cleaning of backup and EEPROM emulation partition, restarts the device with application executable

2. EtherCAT EEPROM emulation. If empty, it is initialized with default settings during first init

3. Application executable implements EtherCAT SSC stack. Downloads new  firmware to backup partition via FoE incl. error checks. If success, issues power on reset to trigger reprogramming of application by bootloader executable

4. Backup buffer is used to store new firmware by application executable. Last flash page is reserved for meta info. Only the size of new FW is stored inside meta info. Backup buffer is checked by bootloader to reprogram application executable after integrity of firmware is proven. Firmware integrity check is done in various ways including CRC, password check (via TwinCAT during firmware update), and MD5 algorithm as in ETG.5003.0002 standards. For more information, check the [ETG webpage](https://www.ethercat.org/en/downloads/downloads_AE90FE7D69324C6B8F79DDBAD4488DB7.htm)

   **Figure 4. FoE host/slave flowchart**

   <img src="images/flow.jpg" width="800" height="567">

5. In the FoE project, check the file *firmwareupdate_SSC.c* line 56, which includes an expected MD5 value. Application executable compares this value with the program's own calculated MD5 value during the firmware update step for FoE integrity verification as shown below. You can find the necessary MD5 files under the firmware folders. If you want to use a custom binary file to upload other than the included ones, then you need to also provide the binary file's expected MD5 value by replacing it in line 56. The most direct way to find the expected MD5 for a custom binary file is to use Windows command prompt. Open a command prompt, go to the directory **-path to your binary file's folder-** then enter the command **'certutil -hashfile "firmware_crc.bin" MD5'**. Replace the name of the binary file with your custom file name. The output of the command gives the expected MD5 value which you can enter it to line 56 for a custom binary file

   <img src="images/md5.jpg" width="700" height="77">

6. In both FoE and Bootloader projects, we use a modified linker script in order to correctly program the specified location of the flash


## Operation


### Generating Slave Stack Code (SSC) and EtherCAT Slave Information (ESI) files

1. Use the spreadsheet (*XMC_ESC.xlsx*) provided in the example project (FoE project) to define your EtherCAT slave object dictionary (after creating the project in ModusToolbox&trade;, you can find this spreadsheet under **imports** > **mtb-xmc-ecat** > **ssc_config** folder). The Beckhoff SSC Tool uses the spreadsheet as an input to generate output files. The generated EtherCAT Slave Stack Code applies for XMC4800. The generated EtherCAT Slave Information (ESI) file applies for the EtherCAT host, where the relevant interface information about the slave is stored

   **Figure 5. EtherCAT Slave Information**
   
   <img src="images/objects.png" width="400" height="434">


2. Double-click the spreadsheet to open it. Check the content of the file. The data defined in both I/O directions is 4 x 16-bit integers and 8 x 1-bit Booleans. For details on how to define your own object dictionary, see the *EtherCAT Slave Design Quick Guide.pdf* inside the SSC Tool

   **Figure 6. SSC Tool**
   
   <img src="images/design.png" width="500" height="180">

3. Start the SSC Tool and create a new project: **File** > **New**. Select **Custom** and click **Import**. Select the configuration xml file inside the example project (under **imports** > **mtb-xmc-ecat** > **ssc_config** folder) and import it. Select Infineon device inside the dropdown list (Infineon XMC&trade; EtherCAT hardware) and click **OK**. If a popped window appears and asks for **Add patch to project**, select **No**. Your project will be created

   **Figure 7. Project creation**
   
   <img src="images/importcn.jpg" width="800" height="326">

4. Check the settings inside SlaveInformation: Vendor ID, vendor name, product ID, and product code are customer-specific and are used by the host to identify the slave. Define the revision number, serial number, device name, and HW/SW version per the requirement. The vendor ID/name and product code assigned to Infineon can be used for the evaluation purpose only. For production, your own vendor ID/name assigned by the EtherCAT Technology Group is mandatory

   **Figure 8. Slave information**
   
   <img src="images/ssc.png" width="500" height="318">

5. Enable the FoE and Bootstrap mode support by editing the value as '1' as shown in the figure below

   **Figure 9. Enable FoE and Boot support for the stack**
   
   <img src="images/support.jpg" width="300" height="305">

6. In order to use the CE properly with XMC4300/4800 generated EtherCAT stack, click to **Add File(s)** button to include the patch file in the stack. Select the patch file (already included in the project), then open it. Select **OK** if a window appears

   **Figure 10. Adding patch file**
   
   <img src="images/patchs.jpg" width="500" height="368">

7. Import the spreadsheet, which defines the interface of your EtherCAT node. In SSC Tool, go to **Tool** > **Application** > **Import** and select the spreadsheet file (excel file for objects) provided inside the example project

8. Click **Project** > **Create new Slave Files** to start file generation. Adapt the destination folder for the EtherCAT SSC and ESI files. For this example, you can save the files under the project path following the location **imports** > **mtb-xmc-ecat** > **ssc_config** folder

9. Check the availability of the generated SSC

   **Figure 11. Generated SSC**
   
   <img src="images/src.jpg" width="300" height="638">

10. Inside the *XMC_ESC.c* generated file, implement the link to your application as shown in the following figure. Modify the source code accordingly, which copies the application data to/from ESC memory to the local application memory:

      **Before copying the data**

      <img src="images/beforein.png" width="500" height="122"> 

   
      **After copying the data**

      <img src="images/afterin.png" width="500" height="59">

      
      **Code**
      ```
      memcpy(pData,&(((UINT16 *)&IN_GENERIC0x6000)[1]),SIZEOF(IN_GENERIC0x6000)-2);
      ```
      
      **Before copying the data**

      <img src="images/beforeout.png" width="500" height="122"> 

      
      **After copying the data**

      <img src="images/afterout.png" width="500" height="59">

      
      **Code**
      ```
      memcpy(&(((UINT16 *)&OUT_GENERIC0x7000)[1]),pData,SIZEOF(OUT_GENERIC0x7000)-2);
      ```

      
      **Before copying the data**

      <img src="images/beforeapp.png" width="500" height="141">

      
      **After copying the data**

      <img src="images/afterapp.png" width="500" height="91">

      
      **Code**
      ```
      void process_app(TOBJ7000 *OUT_GENERIC, TOBJ6000 *IN_GENERIC);
      void APPL_Application(void)
      {
         process_app(&OUT_GENERIC0x7000, &IN_GENERIC0x6000); 
      }
      ```
      Then check the function APPL_StopMailboxHandler, it is called when slave is requested INIT state. The function "void FWUPDATE_StateTransitionInit(void)" of the example implementation is called to indicate the slave state changes from BOOT to INIT

      **Before copying the data**

      <img src="images/bappl.jpg" width="250" height="62"> 

      
      **After copying the data**

      <img src="images/aappl.jpg" width="300" height="113">

      
      **Code**
      ```
      void FWUPDATE_StateTransitionInit(void);
      UINT16 APPL_StopMailboxHandler(void)
      {
         FWUPDATE_StateTransitionInit();

         return ALSTATUSCODE_NOERROR;
      }
      ```

11. Copy the *XMC_ESC.xml* generated ESI file (by default, generated under the *ssc_config* folder) into the TwinCAT EtherCAT folder (default path is *C:\TwinCAT\3.1\Config\Io\EtherCAT*). If any TwinCAT program is running, restart it

      **Figure 12. Copy the ESI file**
      
      <img src="images/tcat.png" width="400" height="272">

      > **Note:** After the stack generation, open the project workspace and delete the *holder.c* file, as it is no longer needed. After that, open the project *Makefile* and delete all the lines starting with **CY_IGNORE** as shown in the following figure

      <img src="images/ignore.jpg" width="400" height="187">


### Building and running the project

1. Use SEGGER J-Flash Lite to clean the flash of XMC4800, which is located in **Program Files** > **SEGGER** > **JLink** > **JFlashLite**. Open the tool, select the target device as **XMC4800-2048**, and then click **Erase Chip** as shown in the following figure

   **Figure 13. Cleaning the flash of XMC4800**
   
   <img src="images/jlink.png" width="300" height="168">

2. Open the XMC4800 FoE Bootloader project first in the workspace and build it using the **Build Project** option from the Quick Panel. If there are any library-related issues, run the `make getlibs` command from the ModusToolbox&trade; IDE's terminal window, and retry building as shown in the following figure. Then from the **Launches** window under Quick Panel, select **ProjectName Debug (Jlink)** option to start debugging mode

   **Figure 14. Build the project**
   
   <img src="images/build.jpg" width="500" height="127">

3. In Debug mode, program should automatically pause at the breakpoint. At this step, stop the debug mode as seen in the figure below

   **Figure 15. Stop debug mode**
   
   <img src="images/stop.jpg" width="327" height="147">

4. Now, switch to the XMC4800 FoE project and build it the same way as described in previous steps by using the Quick Panel window. In case of any library related issues, run the `make getlibs` command from the ModusToolbox&trade; IDE's terminal window, retry building. After the FoE project is built, select **ProjectName Debug (Jlink)** option from the **Launches** window under Quick Panel to start debugging mode. Program should automatically stop at the breakpoint. Click the "Continue" icon to flash the application executable into XMC4800 as shown below. LED2 on the board should start blinking at 20 Hz. If the previous steps are correct, the Ethernet IN-port should be also flashing

   **Figure 16. Flash FoE code**
   
   <img src="images/cont.jpg" width="348" height="182">

5. Start the TwinCAT XAE Shell from the Windows start menu, create a new TwinCAT project, right-click **I/O-Devices**, and select **Add New Item**. Choose the **EtherCAT Master** option with your target type and click **Ok**

   **Figure 17. EtherCAT Master**
   
   <img src="images/master.png" width="500" height="284">


6. Select and search the network adapter you want to use

   > **Note:** If the device is not found, install the respective device driver and follow the instructions by TwinCAT, clicking the Compatible Devices button

7. Right-click the EtherCAT Master and select **Scan Boxes**

8. Observe that the slave appears as a node on the EtherCAT master bus. The RUN-LED is flashing indicating the PREOP state

   **Figure 18. EtherCAT slave**
   
   <img src="images/subd.png" width="300" height="236">

9. **EtherCAT master view:** Inside the EtherCAT master online state, see the queued frames counting up, the connected slave and its PREOP state <br> **EtherCAT slave view:** The slave PREOP state is indicated within the TwinCAT system manager

   **Figure 19. TwinCAT system manager**
   
   <img src="images/pre.png" width="800" height="450">


10. Set the master device to free run mode by clicking the "Toggle Free Run" icon on the upper side as shown below. Under the "Online" window of the master device, State of the slave device should change from PREOP to OP mode

      **Figure 20. Free run mode**
      
      <img src="images/freerun.jpg" width="500" height="311">


11. From the left side in the Solution Explorer window, select the slave device (**Box 1 - XMC_ESC** by default), and open the "Online" window. Device should be in OP state. Select "Bootstrap" state, and click **Download** from the File Access section as shown below

      **Figure 21. Switch to Bootstrap mode**
      
      <img src="images/boot.jpg" width="500" height="310">

12. In the popped window, go to your workspace - FoE project, find the **firmware/image_2Hz** folder. Make sure that the file types for the search is set to **All files**. Select the new binary file as shown in the figure below and click open

      **Figure 22. Select the new binary file**
      
      <img src="images/binary.jpg" width="400" height="241">

13. TwinCAT should ask the password for the new binary file in a popped window, type 'beefbeef' to download the new binary file into the XMC4800

      **Figure 23. Enter the password**
      
      <img src="images/pass.jpg" width="400" height="148">

14. While the firmware is downloaded to the backup partition, a progress bar in the bottom right corner of the TwinCAT window indicates the upload status

      **Figure 24. Upload status in TwinCAT**
      
      <img src="images/progress.jpg" width="345" height="108">

15. After the upload is complete, go back to the slave device's "Online" window, and set the device back to 'INIT' state. This triggers the restart of the device with bootloader executable. Firmware inside the application partition will be updated.

      **Figure 25. Switch to INIT state to trigger FoE**
      
      <img src="images/init.jpg" width="400" height="328">

16. observe the LED2 blinking rate is changed to 2 Hz, indicating that the firmware update is successfully completed

      **Figure 26. Updated blink rate for LED2**
      
      <img src="images/blink.jpg" width="300" height="195">


## Debugging

You can debug the example to step through the code.


<details><summary><b>In Eclipse IDE</b></summary>

Use the **\<Application Name> Debug (JLink)** configuration in the **Quick Panel**. For details, see the "Program and debug" section in the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide).


</details>


<details><summary><b>In other IDEs</b></summary>

Follow the instructions in your preferred IDE.

</details>


## Design and implementation


### Resources and settings

The project uses a custom *design.modus* file for the EtherCAT configuration, which is located under *templates* folder.

## Related resources

Resources  | Links
-----------|----------------------------------
Code examples  | [Using ModusToolbox&trade;](https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software) on GitHub
Device documentation  | [XMC4800 datasheet](https://www.infineon.com/dgdl/Infineon-XMC4700-XMC4800-DataSheet-v01_03-EN.pdf?fileId=5546d462518ffd850151908ea8db00b3) <br/> [XMC4800 reference manual](https://www.infineon.com/dgdl/Infineon-ReferenceManual_XMC4700_XMC4800-UM-v01_03-EN.pdf?fileId=5546d462518ffd850151904eb90c0044)
Development kits | [XMC4800 Relax EtherCAT Kit](https://www.infineon.com/cms/en/product/evaluation-boards/kit_xmc48_rlx_ecat_v2.1/)
Libraries on GitHub | [mtb-xmclib-cat3](https://github.com/Infineon/mtb-xmclib-cat3) - XMC&trade; Peripheral Driver Library (XMCLib) <br/> [mtb-xmc-emeeprom](https://github.com/Infineon/mtb-xmc-emeeprom) - XMC&trade; emulated EEPROM middleware library <br/> [mtb-xmc-ecat](https://github.com/Infineon/mtb-xmc-ecat) - XMC&trade; EtherCAT middleware library
Tools  | [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSOC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development

<br>


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.

For XMC4000 MCU devices, see [32-bit XMC4000 industrial microcontroller based on Arm&reg; Cortex&reg;-M](https://www.infineon.com/cms/en/product/microcontroller/32-bit-industrial-microcontroller-based-on-arm-cortex-m/32-bit-xmc4000-industrial-microcontroller-arm-cortex-m4/).

For more information about EtherCAT, see [EtherCAT](https://www.ethercat.org/default.htm) webpage.


## Document history

Document title: *CE242552* – *XMC4800 Firmware Update over EtherCAT*

 Version | Description of change
 ------- | ---------------------
 1.0.0   | New code example

<br>


All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

PSOC&trade;, formerly known as PSoC&trade;, is a trademark of Infineon Technologies. Any references to PSoC&trade; in this document or others shall be deemed to refer to PSOC&trade;.

---------------------------------------------------------

(c) 2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG. All rights reserved.
This software, associated documentation and materials ("Software") is owned by Infineon Technologies AG or one of its affiliates ("Infineon") and is protected by and subject to worldwide patent protection, worldwide copyright laws, and international treaty provisions. Therefore, you may use this Software only as provided in the license agreement accompanying the software package from which you obtained this Software. If no license agreement applies, then any use, reproduction, modification, translation, or compilation of this Software is prohibited without the express written permission of Infineon.
<br>
Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A SPECIFIC USE/PURPOSE OR MERCHANTABILITY. Infineon reserves the right to make changes to the Software without notice. You are responsible for properly designing, programming, and testing the functionality and safety of your intended application of the Software, as well as complying with any legal requirements related to its use. Infineon does not guarantee that the Software will be free from intrusion, data theft or loss, or other breaches (“Security Breaches”), and Infineon shall have no liability arising out of any Security Breaches. Unless otherwise explicitly approved by Infineon, the Software may not be used in any application where a failure of the Product or any consequences of the use thereof can reasonably be expected to result in personal injury.
