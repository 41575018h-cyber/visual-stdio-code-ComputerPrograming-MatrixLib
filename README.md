# Matrix Operations Library

國立臺灣師範大學 電機工程學系
程式設計｜講義 9-2 矩陣函式庫協作練習

## 1. 專案介紹

本專案使用 C 語言實作矩陣運算函式庫，以 3×3 矩陣為主要運算對象，
透過模組化程式設計將不同運算功能獨立實作，並使用 Git 與 GitHub
進行版本控制、分支管理及團隊協作。

## 2. 開發環境

- Programming Language：C99
- IDE：Visual Studio Code
- Compiler：GCC
- Version Control：Git、GitHub

## 3. 矩陣運算功能

| No. | 功能 | Function |
|-----|------|----------|
| 1 | 矩陣加法 | matrixAdd() |
| 2 | 矩陣逐元素相乘 | elementWiseMultiply() |
| 3 | 矩陣乘法 | matrixMultiply3x3() |
| 4 | 轉置矩陣 | transpose() |
| 5 | 二階行列式 | determinant2x2() |
| 6 | 三階行列式 | determinant3x3() |
| 7 | 伴隨矩陣 | adjoint() |
| 8 | 反矩陣 | invMatrix3x3() |
| 9 | 偽逆矩陣 | pseudoInverse() |

## 4. 專案檔案架構

| 檔案名稱 | 說明 |
|---------|------|
| matrix.h | 矩陣函式宣告 |
| matrixAdd.c | 矩陣加法 |
| elementWiseMultiply.c | 矩陣逐元素相乘 |
| matrixmultiply.c | 矩陣乘法 |
| matrixOp.c | 轉置、行列式、伴隨矩陣及反矩陣等運算 |
| test_matrixAdd.c | 矩陣加法測試 |
| test_elementWiseMultiply.c | 逐元素相乘測試 |
| test.c | 主程式及整合測試 |

## 5. 編譯與執行

### Compile

    gcc -std=c99 -Wall -Wextra *.c -lm -o matrix_test.exe

### Run (Windows PowerShell)

    .\matrix_test.exe

### Expected Result

    PASS: all 9 matrix operations

## 6. 程式設計說明

- 使用標頭檔統一管理函式宣告。
- 採用模組化設計，提升程式的可讀性及維護性。
- 使用靜態記憶體配置儲存運算結果。
- 矩陣資料採用 Row-major Order 儲存。
- 函式回傳的結果由函式庫管理，不需要使用 free()。
- 同一函式再次呼叫時會覆寫前一次的結果。
- 針對不可逆矩陣及部分異常輸入進行處理。

## 7. GitHub 協作流程

1. 建立 GitHub Repository。
2. 由組長建立標頭檔及功能分支。
3. 組員於各自負責的分支進行開發。
4. 透過 Commit 與 Push 提交程式。
5. 透過 Pull Request 進行程式整合。
6. 修復整合過程中產生的問題。
7. 完成編譯及整合測試後合併至 main。

### Branches

| Branch | 功能 |
|--------|------|
| main | 最終整合版本 |
| feature/matrixAdd | 矩陣加法 |
| feature/elementWiseMultiply | 逐元素相乘 |
| feature/-matrixMultiply | 矩陣乘法 |
| feature/transpose | 轉置矩陣 |
| feature/inv_Matrix | 反矩陣 |
| fix/matrix-integration | 函式整合、錯誤修復及測試 |

## 8. 測試結果

本專案已完成九項矩陣運算的整合測試，並針對矩陣維度不一致、
不可逆矩陣及零矩陣等情況進行測試。

九項矩陣運算皆通過目前的測試案例。
| 組員 | GitHub／Git 作者名稱 | 主要工作 |
|---|---|---|
| 蔡友棋（組長） | 41575018h-cyber | 專案管理、標頭檔、分支建立、程式整合及測試 |
| 黃宇綸 | mycowbay20080726 | 矩陣加法、逐元素相乘 |
| 高子淇 | 41575003h-ui | 矩陣乘法、反矩陣相關開發 |
| 呂孟峋 | Karry2006 | 轉置矩陣、反矩陣 |
