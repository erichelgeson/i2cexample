#ifndef I2C_H
#define I2C_H

#define I2C_INST i2c_default ///i2c0
#define I2C_SPEED 400000

#define SCREEN_ADDRESS 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define LETTER_HEIGHT 8

void setup_i2c();
void display_ip(const char* ip);
void screen_write(const char* message, int row = 0, int x = 0, bool clear = false);
void ping_bluescsi();
bool bluescsi_connect();
#endif //I2C_H
