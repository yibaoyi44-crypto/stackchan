# stackchan

`stare/stare.ino`：平时眨眼，摸头顶就慢慢转过来眯眼盯 5 秒。

状态：还没编译过，也没上过实机。

到货后（Arduino IDE）：

1. 开发板管理器装 M5Stack，板子选 M5CoreS3
2. 库管理器装 M5StackChan，依赖一起装
3. 先跑库自带的 `Servo/HomeCalibration` 校准归位
4. 打开 `stare/stare.ino`，插 USB-C，点上传
