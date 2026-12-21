# 9C-HTP100 Project Directory Guide

Medical device embedded project workspace structured around ISO 13485 (DHF/DMR), IEC 62304, and IEC 60601 / YY 9706 workflows.
All folder names use ASCII English without spaces to ensure full compatibility with embedded toolchains (Keil/IAR/GCC/CMake), EDA (Altium/Cadence/KiCad), and CAD tools.

## Directory Structure

| Folder | Subfolders | Purpose / 对应内容 |
| :--- | :--- | :--- |
| `00_Project_Mgmt` | *(flat)* | Schedule (WBS), meeting minutes, kickoff decks, project contacts / 项目计划、会议纪要、沟通记录 |
| `01_Design_Dev` | `Design_Changes_ECN` | **DHF 设计开发文档**<br>PRD/SRS/HRS、架构与通信协议、ISO 14971/FMEA、验证确认(V&V)、评审与设计变更单 (`Design_Changes_ECN`) |
| `02_Hardware` | `01_EDA_Projects`<br>`02_Outputs_BOM`<br>`03_Test_Debug` | **硬件工程**<br>8 块板卡完整 KiCad 10 工程（含原理图 `.kicad_sch`、本地符号/封装库 `local.kicad_sym`/`footprints.pretty` 与网络关联 PCB 走线 `.kicad_pcb`，`01_EDA_Projects`）、各板卡原始 Gerber/钻孔/坐标/BOM/PDF/实物图 (`02_Outputs_BOM`)、调测日志 (`03_Test_Debug`) |
| `03_Software` | `01_Firmware`<br>`02_Host_Tools`<br>`03_Releases` | **软件与固件**<br>固件源码工程（`01_Firmware/9C-HTP100-System` 主机/屏幕/协议联合工程、`01_Firmware/htp100-fixture-work` 综合工装固件）、独立上位机与工具扩展目录 (`02_Host_Tools`)、正式发布包(hex/bin/elf + Release Notes) |
| `04_Mechanical` | `01_3D_Models`<br>`02_2D_Drawings`<br>`03_Harness_Label` | **结构与外观 (3D/2D)**<br>STEP/IGS/整机与PCBA装配体、DWG/DXF/板框限高图、线束/接插件/面板丝印与标签 |
| `05_Vendor_Modules` | `01_Datasheets`<br>`02_Modules_SDK`<br>`03_Certificates` | **供应商与模块资料**<br>器件规格书/参考手册/勘误表、外购模块(电源/屏/传感器/无线)与原厂SDK、关键件安规认证(UL/TUV/CQC/RoHS) |
| `06_Compliance_Test` | `01_Submission_Docs`<br>`02_Safety_EMC`<br>`03_Env_Reliability`<br>`04_SW_Testing` | **送检与注册检验**<br>产品技术要求(PTR)/关键件清单(CCL/CDF)/说明书、安规(60601/9706)与EMC摸底整改及报告、环试/可靠性、软件评测与网络安全 |
| `07_Production` | `01_Release_Package`<br>`02_Flashing_Calib`<br>`03_Test_Fixtures`<br>`04_Pilot_Issues` | **生产与工艺 (DMR)**<br>冻结生产受控包、量产烧录文件与校准SOP、产测工装/治具资料（工装固件源码位于 `03_Software/01_Firmware/htp100-fixture-work`）、试产总结与不良分析(FA) |
| `08_Company_Proprietary` | `01_Templates_Specs`<br>`02_Proprietary_Data`<br>`03_Internal_Tools` | **公司私有格式与内部体系**<br>公司QMS模板与内部规范、私有/加密格式及PLM/ERP导出数据、公司内部专用工具与公共库 |
| `99_Archive` | *(flat)* | Superseded major versions and obsolete phase backups (e.g. `2026-06_EVT_Old/`) / 历史大版本归档 |

## Naming & Version Conventions (建议命名规范)

1. **File naming**: `<Project>_<Module>_<DocType>_V<Major>.<Minor>_<YYYYMMDD>.<ext>`
   - Example: `9C-HTP100_MainBoard_SCH_V1.2_20261221.pdf`
   - Example: `9C-HTP100_FW_V1.0.3_20261221.bin`
2. **Board / Phase grouping**: Create sub-folders only by **board name or hardware revision** when multiple boards exist (e.g., `02_Hardware/01_EDA_Projects/MainBoard_V1.0/`, `PowerBoard_V1.0/`).
3. **Avoid duplicate "final" copies**: Move obsolete drafts to `99_Archive` instead of naming files `_final_v2_new`.
4. **Source code**: Keep Git repositories inside `03_Software/01_Firmware` or `02_Host_Tools`, and only place formally released build artifacts in `03_Software/03_Releases` and `07_Production/01_Release_Package`.
