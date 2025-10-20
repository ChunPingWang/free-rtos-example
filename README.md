
# Arduino FreeRTOS 範例專案設定步驟


## 0. 安裝 Arduino CLI
Arduino CLI 是官方命令列工具，可用於編譯、上傳、管理程式庫與開發板。請在終端機執行以下指令安裝 Arduino CLI：
```zsh
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh
```
安裝完成後，將安裝目錄（如 `/home/user/workspace/Arduino_FreeRTOS/examples/bin`）加入環境變數，確保可在任何目錄下執行：
```zsh
export PATH=$PATH:/home/user/workspace/Arduino_FreeRTOS/examples/bin
```


## 1. 設定 Arduino CLI 路徑
（如已在上一步設定可略過）
將 Arduino CLI 安裝目錄加入環境變數，讓系統能找到 `arduino-cli` 指令。
```zsh
export PATH=$PATH:/home/user/workspace/Arduino_FreeRTOS/examples/bin
```


## 2. 初始化 Arduino CLI
第一次使用 Arduino CLI 時，需建立設定檔，讓 CLI 正確管理開發板與程式庫。
```zsh
arduino-cli config init
```


## 3. 安裝開發板核心
Arduino CLI 需安裝對應的開發板核心（Core），才能編譯與上傳程式。
以 Arduino Uno 為例：
```zsh
arduino-cli core update-index      # 更新可用核心清單
arduino-cli core install arduino:avr  # 安裝 AVR 系列核心
```


## 4. 安裝 FreeRTOS 函式庫
本專案範例需用到 FreeRTOS 函式庫，請執行：
```zsh
arduino-cli lib install Arduino_FreeRTOS_Library
```


## 5. 編譯範例程式
使用 Arduino CLI 編譯範例程式，需指定板子型號（fqbn）與範例目錄。
以 Uno 為例，編譯 `_01-TaskSwitching.ino`：
```zsh
arduino-cli compile --fqbn arduino:avr:uno /home/user/workspace/Arduino_FreeRTOS/examples/_01-TaskSwitching
```
編譯成功後，會在該目錄下產生二進位檔（.hex）。


## 6. 上傳程式到板子（選擇性）
編譯完成後，可將程式上傳至 Arduino 板子。
先查詢板子連接埠：
```zsh
arduino-cli board list
```
假設埠口為 `/dev/ttyACM0`，則執行：
```zsh
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno /home/user/workspace/Arduino_FreeRTOS/examples/_01-TaskSwitching
```
完成後，板子即會執行範例程式。

---


如需編譯其他範例，請將 `--fqbn` 與路徑替換成對應型號與目錄。
每個步驟皆有註解，協助新手快速完成環境建置與程式編譯。
