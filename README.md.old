# BlueSCSI Toolbox Web - Edition

BlueSCSI Toolbox - Web Edition allows for you to control your BlueSCSI via a Web interface - from your phone, modern computer, or even your retro computer!

It supports mounting drive images, ejecting images, runtime configuration of the BlueSCSI, and a lot more.

## Alpha

### How to set up

#### Desktop with qwiic connector

Connect the `qwiic` connector from the BlueSCSI Desktop to pins `6`, `7`, and `3.3v`, `GND` of the second Pico-W. This will allow `i2c` communication between the two.

Flash the `BlueSCSI-Toolbox-Web.uf2` to this second pico.

Make sure you have the matching provided `i2c` BlueSCSI firmware on the BlueSCSI.

The Web Toolbox will grab your SSID and Password from the BlueSCSI's ini file defined the same way it is for Daynaport networking. Note your BlueSCSI does not have to be Wi-Fi enabled.
```ini
[SCSI]
WiFiSSID=MyWiFi
WiFiPassword=pass123
```

Power up your BlueSCSI - your BlueSCSI Toolbox web sever should also be powered up via `i2c`

If your network supports mdns (many do) you should be able to access the BlueSCSI Web Toolbox at http://bluescsi.local

If not you may access it via IP. You may need to connect the BlueSCSI Web Toolbox pico via USB and grab the IP. If you have an `i2c` screen hooked up it will display the IP.

### Known Issues and coming features

* Bug: Accessing the site before the http server starts (LED is on) may cause it to crash(bug in LWIP)
* Bug: Displayed logs are truncated
* Bug: Create Drive does not check free space
* Bug: Create Drive images are not zeroed out or formatted
* Bug: Unable to re-enable images (only disable)
* Bug: Free Space is reported incorrectly
* Feature: Log IP address to BlueSCSI log file for easier access
* Continue to polish UI.
* Feature: Generic file management in UI (backend done)
* Feature: Upload small files to the BlueSCSI SD card.
  * Note: i2c is not fast, so this will be limited in size.
* Feature: Download small files from the BlueSCSI SD card.
  * Note: i2c is not fast, so this will be limited in size.
* Task: cleanup and buffer commands on BlueSCSI side.
* Task: cleanup logging
---
### Dependencies:
- CMake 3.19+
- ARM GNU toolchain
- [Perl](https://www.perl.org/get.html) (should be already present on *nix systems)

For the first two you can refer to [these instructions](https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf#%5B%7B%22num%22%3A39%2C%22gen%22%3A0%7D%2C%7B%22name%22%3A%22XYZ%22%7D%2C115%2C841.89%2Cnull%5D)


