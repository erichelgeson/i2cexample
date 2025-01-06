Notes:
Pico's i2c fifo buffer is 16kb

# i2c/web features

## Definitions
Web Server Pico == Server
BlueSCSI Pico == Client

# Generic Command Descriptor

CDB: A 10 byte CDB sent by the server to the client.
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
|-----+------                 Data sent length                        --------|
| 3   |                                                                 (MSB) |
|-----+-----------------------------------------------------------------------|
| 4   | (LSB)                                                                 |
|-----+                                                                       |
| 5   |                                                                       |
|-----+------                 CMD specific options                    --------|
| 6   |                                                                       |
|-----+                                                                       |
| 7   |                                                                 (MSB) |
|-----+-----------------------------------------------------------------------|
| 8   |                   Reserved                                            |
|-----+-----------------------------------------------------------------------|
| 9   |                   Reserved                                            |
+=============================================================================+
```

## Commands 

### BlueSCSI Status
> Sends the current state of the BlueSCSI. On startup this method is called to get the device metadata such as board, release, configured devices, etc.
```
CMD: I2C_CMD_BLUESCSI_STATUS_0xB0
SCSI ID: n/a
Cmd Specific: 
Refresh Option (1 byte)
  Option 0 (default) full metadata refresh
  Option 1 Only refresh images
  Option 2 Only refresh i2c devices
Server Send len: 0
Client Resp len: sizeof(bluescsi_data_t) || sizeof(images) || sizeof(i2c_devices)
```
### Disable/Enable drives
> Given an ID and a option flag, disable or enable the drive at that ID. Effective next restart. Client responds with one byte for success or failure.
```
CMD: I2C_CMD_BLUESCSI_DRIVE_ENABLEDISABLE_0xB1
Option Enable/Disable
SCSI ID: 0x01
Server Send len: 0
Client Resp len: Fixed: 1 byte bool
```
### Rename/move files
> Given 2 full paths seperated by \0, move the file to that location. 
```
CMD: I2C_CMD_BLUESCSI_FILE_RENAME_0xB2
Option: N/A
SCSI ID: N/A
Server Send len: Dynamic. Max: ((64*3)*2)+2
    Example data: Server Data: 'source.txt\0destination.txt\0'
Client Resp len: Fixed: 1 byte bool
```
### Eject a removable device
> Given a non-fixed disk device, eject the current media.
```
CMD: I2C_CMD_BLUESCSI_EJECT_0xB3
Option: n/a
SCSI ID: 0x01
Server Send len: Fixed 0
Client Resp len: None.
```
### View/Save bluescsi.ini
> View or save the current ini file. A restart may be required of the BlueSCSI for settings to be applied.
```
CMD: I2C_CMD_BLUESCSI_INI_0xB4
Option: 0 View ini, 1 - Save ini
SCSI ID: n/a
- View ini:
  Server Send len: View: 0
  Client Resp len: Fixed: Fixed 0x1000 // 4k buffer
- Save ini:
  Server Send len: View: Fixed 0x1000 // 4k buffer
  Client Resp len: Fixed: 0
```
### View the last 4kb of logs
> Send the last 4kb of log file.
```
CMD: I2C_CMD_BLUESCSI_LOG_0xB5
Option: n/a
SCSI ID: n/a
Server Send len: None
Client Resp len: Fixed 0x1000 // 4k buffer
```
### Restart the device/Restart to bootloader
```
CMD: I2C_CMD_BLUESCSI_REBOOT_0xB6
Option: 0 Normal/ 1 Bootloader
SCSI ID: n/a
Server Send len: None
Client Resp len: None
```
### Create blank drive
> Given the file size, create a Fixed disk type of the size given. HD<SCSI_ID> <Size>MB.hda
> User may rename it after creation.
```
CMD: I2C_CMD_BLUESCSI_CREATE_DRIVE_0xB7
Option: n/a
SCSI ID: 0x01
Option1: 2 bytes - size in mb: 0x8000 max
Server Send len: None
Client Resp len: Fixed: 1 byte bool
```
### enable/disable debug
> Enables or disables debug.
```
CMD: I2C_CMD_BLUESCSI_DEBUG_0xB8
Option: Enable/Disable
SCSI ID: Bitwize mask of ID's to enable
Server Send len: Fixed 0
Client Resp len: Fixed 0
```

### Dir
> List contents of given directory on the SD card.
> Will truncate if over 4096 bytes of data.
```
CMD: I2C_CMD_BLUESCSI_DIR_0xBB
Option: n/a
SCSI ID: n/a
Server Send len: 3*MAX_FILENAME_LEN (3 dirs deep)
Client Resp len: Fixed 4096
```

## Data structures:
```c++
typedef enum {
  TARGET = 0,
  INITIATOR = 1,
  BRIDGE = 2,
} bluescsi_mode_t;

typedef enum {
  FIXED,
  REMOVEABLE,
  OPTICAL,
  FLOPPY_14MB,
  MO,
  SEQUENTIAL,
  NETWORK,
  ZIP100,
} bluescsi_drive_type_t;

typedef enum {
  QUIRKS_NONE = 0,
  QUIRKS_APPLE = 1,
  QUIRKS_OMTI = 2,
  QUIRKS_XEBEC = 4,
  QUIRKS_VMS = 8,
  QUIRKS_X68000 = 16,
} bluescsi_quirks_t;

struct image_fields {
  uint8_t image_directory:1;
  uint8_t is_raw:1;
  uint8_t reserved:6;
};

struct bluescsi_flags {
  uint8_t debug_enabled:1;
  bluescsi_mode_t mode:2 = TARGET;
  uint8_t reserved:5;
};

typedef struct {
  char filename[MAX_FILENAME_LEN];
  unsigned int file_size_kb;
  bluescsi_drive_type_t type; /** fixed, cd, etc */
  bluescsi_quirks_t quirks;
  image_fields fields;
  uint8_t reserved[8];
} bluescsi_images_t;

typedef struct {
  uint8_t rotary_encoder_address = I2C_UNSET_ADDRESS;
  uint8_t screen_address = SCREEN_ADDRESS;
  uint8_t button1_address = I2C_UNSET_ADDRESS;
  uint8_t button2_address = I2C_UNSET_ADDRESS;
  uint8_t button3_address = I2C_UNSET_ADDRESS;
  uint8_t button4_address = I2C_UNSET_ADDRESS;
  uint8_t button5_address = I2C_UNSET_ADDRESS;
  uint8_t button6_address = I2C_UNSET_ADDRESS;
  uint8_t button7_address = I2C_UNSET_ADDRESS;
} bluescsi_i2c_devices_t;

typedef struct {
  uint8_t toolbox_api_version = 0;
  char bluescsi_fw_version[15]{}; /**< 2024.12.01-dev\0 >*/
  char ssid[64]{};
  char key[64]{};
  uint8_t initiator_id = 7;
  bluescsi_flags flags;
  uint16_t free_space_mb;
  uint8_t reserved[16]{};
  bluescsi_i2c_devices_t i2c_devices;
  bluescsi_images_t images[SCSI_DEVICES_NUM]{};
} bluescsi_data_t;
```