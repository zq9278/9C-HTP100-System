# 9C-HTP100 Project Directory Guide

本项目目录已严格按照 `_Project_Template` 标准结构整理，围绕医疗器械研发与质量体系（ISO 13485 DHF/DMR、IEC 62304、GB 9706 / IEC 60601）实施**五区分离**：模板、源文件、签字下发版、阶段发出包、过程归档各自独立，避免源稿与受控版混放、避免不同阶段发包格式冲突。

---

## 顶层五区总览

| 目录 | 管控属性 | 格式要求 | 9C-HTP100 当前内容 |
| :--- | :--- | :--- | :--- |
| `00_Templates` | 空白母版 | 分类存放 | QMS 文档、CAD/EDA、标签母版及交付清单骨架（含 `_发包说明_模板.md`） |
| `01_Source` | **唯一可编辑源 (SSOT)** | **固定结构 + ASCII 英文主目录** | 8 块板卡 KiCad 10 工程与工作件、双板固件与工装源码、3D/2D 结构与线束铭牌、整机/耗材 BOM 与 SOP 源稿、国内外说明书源稿、器件规格书 |
| `02_Controlled_Signed` | **只读受控区** | 轻分类 + 台账管理 | 13 份已签字/盖章 ECN 与物料验证报告、国内注册版说明书 A5 PDF，以及 5 份历史签章作废件（`02_Superseded/`），详见 `_受控文件台账.csv` |
| `03_Stage_Deliverables` | **对外/跨部门快照** | **外规内自由（发出即冻结）** | 各阶段发出的完整资料包（发出时附 `_发包说明.md`；CE 独立软件文件已统一归入同级工程 `../9C-HTP100-CE`） |
| `99_Archive` | 非受控过程归档 | 按主题/日期归档 | 未签字的历史废旧 BOM 表（`Obsolete_BOM/`）与历史检规/说明书草稿（`Obsolete_QC_Manuals/`） |

---

## 文件流转主线

```text
00_Templates (空白模板)
      │ 拷贝新建
      ▼
01_Source (源文件 · 固定格式 · 唯一编辑入口)
      │
      ├─── 审批/签字/盖章 ───▶ 02_Controlled_Signed/01_Current (现行有效受控版)
      │                              │ (升版时旧签字版移入 02_Superseded)
      │                              │
      └─── 未签字打样/摸底 ───┐       │ 正式送检/试产/转产/注册
                             ▼       ▼
                    03_Stage_Deliverables (阶段发出包 · 内部不限格式 · 发出即冻结)
```

---

## `01_Source` 源文件区结构（9C-HTP100 映射）

> `01_Source` 内所有主干目录强制使用 **ASCII 英文 + 下划线（无空格）**，确保 Keil / IAR / GCC / CMake、KiCad 10、SolidWorks / AutoCAD 等工程工具链零路径兼容问题。

| 子目录 | 下级目录 | 9C-HTP100 对应内容 |
| :--- | :--- | :--- |
| `01_Project_Mgmt` | *(扁平)* | 项目计划(WBS)、立项报告、可行性分析、项目任命书、会议纪要等源稿 |
| `02_Design_DHF` | `01_Requirements`<br>`02_Design_Specs`<br>`03_Risk_Mgmt`<br>`04_VV_Traceability`<br>`05_Reviews_ECN` | **DHF 设计开发文档源稿**<br>需求/设计/风险/V&V 源稿；`05_Reviews_ECN/ECN_20260928/` 存放 2026-09-28 设计变更相关 Word 源稿 |
| `03_Hardware` | `01_EDA_Projects`<br>`02_Calc_Debug`<br>`03_Exports_Working` | **硬件源工程**<br>`01_EDA_Projects/` 存放 8 块板卡完整 KiCad 10 工程（含原理图、本地库与 PCB）；`02_Calc_Debug/` 存放电路计算与调试记录；`03_Exports_Working/` 存放 8 块板卡 Gerber/钻孔/坐标/BOM/PDF/实物图工作导出件 |
| `04_Software` | `01_Firmware`<br>`02_Host_Tools`<br>`03_Test_Quality` | **软件与固件源码**<br>`01_Firmware/9C-HTP100-System`（主机 STM32G070 + 屏幕 STM32H750 + 协议与测试工具）、`01_Firmware/htp100-fixture-work`（综合产测工装固件）；`02_Host_Tools/` 与 `03_Test_Quality/` 供独立上位机与质量分析归档 |
| `05_Mechanical` | `01_3D_Models`<br>`02_2D_Drawings`<br>`03_Harness_Label` | **结构与外观源图**<br>`01_3D_Models/`（注塑/机加/电子/包装 STEP）、`02_2D_Drawings/`（工程图 DWG/PDF）、`03_Harness_Label/`（线束/铭牌/包装与丝印 AI/PDF 源文件） |
| `06_Production_DMR` | `01_BOM`<br>`02_Process_SOP`<br>`03_QC_Inspection`<br>`04_Fixtures_Calib` | **生产与工艺源稿 (DMR)**<br>`01_BOM/`（国内及 `CE-BOM/` 整机与耗材 BOM 源表）、`02_Process_SOP/`（11 份装调/生产/烧录/老化/包装 SOP）、`03_QC_Inspection/`（6 份来料/过程/成品检规及耗材标签规范）、`04_Fixtures_Calib/`（工装与校准源稿） |
| `07_Regulatory_Test` | `01_Submission_Docs`<br>`02_Safety_EMC`<br>`03_Env_Reliability`<br>`04_SW_Testing` | **法规与检测源稿**<br>`01_Submission_Docs/`（`Manuals_CN/` 国内说明书 A5 源稿、`EN_Shipping_Docs_20260818/` 英文发货资料）；`04_SW_Testing/` 供国内软件测试源稿归档（CE 独立软件技术文件与补测表统一由 `../9C-HTP100-CE` 管理） |
| `08_Vendor_Reference` | `01_Datasheets`<br>`02_Modules_SDK`<br>`03_Certificates`<br>`04_Standards_Regs` | **外部输入与参考资料**<br>`01_Datasheets/`（电机 `101004000191`、称重传感器 `101004000192`、眼盾芯片 `101004000399` 规格与图纸）、外购模块 SDK、安规证书及适用标准法规 |

---

## 命名与版本红线

1. **源文件（`01_Source`）保持稳定文件名**：迭代靠 Git 提交记录和文档内部修订履历表管理，避免堆叠 `(1)`、`最终版` 等后缀。
2. **签字下发版（`02_Controlled_Signed`）只读受控**：归档后严禁原地覆盖；升版时将旧签字版移入 `02_Controlled_Signed/02_Superseded/` 并同步更新 [02_Controlled_Signed/_受控文件台账.csv](02_Controlled_Signed/_受控文件台账.csv)。
3. **阶段发出包（`03_Stage_Deliverables`）发出即冻结**：外层按 `YYYYMM_<阶段>_<接收方>_<说明>[_R轮次]` 命名，根目录须附 `_发包说明.md`；需修改时回 `01_Source` 改源稿后重新出新轮次包。
4. **Git / LFS 说明**：五区默认全量纳入 Git，`.gitattributes` 已配置各区 PDF/CAD/Office 二进制文件的 Git LFS 追踪；自动化回归 CI 位于 `.github/workflows/test.yml`（指向 `01_Source/04_Software/01_Firmware/9C-HTP100-System`）。
