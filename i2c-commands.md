Notes:
Pico's i2c fifo buffer is 16kb

i2c/web features
CDB:
```
+=====-========-========-========-========-========-========-========-========+
|  Bit|   7    |   6    |   5    |   4    |   3    |   2    |   1    |   0    |
|Byte |        |        |        |        |        |        |        |        |
|=====+=======================================================================|
| 0   |                             Command                                   |
|-----+-----------------------------------------------------------------------|
| 1   | Option |                    SCSI ID                                   |
|-----+-----------------------------------------------------------------------|
| 2   | (LSB)                                                                 |
|-----+------                Data len from server                     --------|
| 3   |                                                                 (MSB) |
|-----+-----------------------------------------------------------------------|
| 4   | (LSB)                                                                 |
|-----+------                Data len from client                     --------|
| 5   |                                                                 (MSB) |
|-----+-----------------------------------------------------------------------|
| 6   | (LSB)                                                                 |
|-----+------                Option 1 (size, other)                   --------|
| 7   |                                                                 (MSB) |
|-----+-----------------------------------------------------------------------|
| 8   |                                                                       |
|-----+-----------------------------------------------------------------------|
| 9   |                                                                       |
+=============================================================================+
```
* List currently used images/files
    - ```CMD: 0xB0
        SCSI ID: n/a
        Server Send len: Fixed: 7 * 65 = 455bytes
        Client Resp len: Fixed: 1 byte 0/1
        ```
* Disable/Enable drives
    - ```CMD: 0xB1
        Option Enable/Disable
        SCSI ID: 0x01
        Server Send len: Fixed: 0
        Client Resp len: Fixed: 1 byte 0/1
      ```
* Rename/move files
    - ```CMD: 0xB2
        Option: Rename/Move
        SCSI ID: N/A
        Server Send len: Fixed (64*2)+2
            Server Data: 'origial.txt\0new.txt\0'
        Client Resp len: Fixed: 1 byte 0/1
      ```
* Eject a removable device
    - ```CMD: 0xB3
        Option: Eject
        SCSI ID: 0x00
        Server Send len: Fixed 0
        Client Resp len: Fixed: 1 byte 0/1
      ```
* Retrieve bluescsi.ini
    - ```CMD: 0xB4
        Option: 0
        SCSI ID: n/a
        Server Send len: Fixed 0x1000 // 4k buffer
        Client Resp len: Fixed: 1 byte 0/1
      ```
* Send bluescsi.ini
    - ```CMD: 0xB4
        Option: 1
        SCSI ID: n/a
        Server Send len: 0
        Client Resp len: Fixed 0x1000 // 4k buffer
      ```
* View the last 4kb of logs?
    - ```CMD: 0xB5
        Option: n/a
        SCSI ID: n/a
        Server Send len: Fixed 0
        Client Resp len: Fixed 0x1000 // 4k buffer
      ```
* Restart the device/Restart to bootloader
    - ```CMD: 0xB6
        Option: Normal/Bootloader
        SCSI ID: n/a
        Server Send len: Fixed 0
        Client Resp len: Fixed 0 (or none)
      ```
* Create blank drive
    - ```CMD: 0xB7
        Option: Normal/Bootloader
        SCSI ID: 0x01
        Option1: size in mb: 0x8000 max
        Server Send len: Fixed 0
        Client Resp len: Fixed 1: 0/1
      ```
* enable/disable debug
    - Enables or disables debug.
    - ```CMD: 0xB8
        Option: Enable/Disable
        SCSI ID: Bitwize mask of ID's to enable
        Server Send len: Fixed 0
        Client Resp len: Fixed 1: 0/1
      ```
* Retrieve BlueSCSI metadata
    - On startup this method is called to get the device metadata such as board, release, configured devices, etc.
    - ```CMD: 0xB9
        Option: n/a
        SCSI ID: n/a
        Server Send len: Fixed 0
        Client Resp len: Fixed: 0xFF
      ```