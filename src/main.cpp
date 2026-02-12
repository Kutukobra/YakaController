#include <Arduino.h>
#include <driver/i2s.h>

#define I2S_SCK 32
#define I2S_SD 33
#define I2S_WS 25

#define BUFFER_LENGTH 64

int16_t g_i2s_buffer[BUFFER_LENGTH];

void setup() 
{
        Serial.begin(115200);
        delay(1000);

        const i2s_config_t i2s_config = {
                .mode = i2s_mode_t(I2S_MODE_MASTER | I2S_MODE_RX),
                .sample_rate = 44100,
                .bits_per_sample = i2s_bits_per_sample_t(I2S_BITS_PER_SAMPLE_16BIT),
                .channel_format = i2s_channel_fmt_t(I2S_CHANNEL_FMT_ONLY_LEFT),
                .communication_format = i2s_comm_format_t(I2S_COMM_FORMAT_STAND_I2S),
                .intr_alloc_flags = 0,
                .dma_buf_count = 8,
                .dma_buf_len = BUFFER_LENGTH,
                .use_apll = false
        };

        if (i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL) != ESP_OK) {
                Serial.println("Failed to install I2S driver.");
                return;
        }

        const i2s_pin_config_t i2s_pin_config = {
                .bck_io_num = I2S_SCK,
                .ws_io_num = I2S_WS,
                .data_in_num = I2S_SD
        };

        if (i2s_set_pin(I2S_NUM_0, &i2s_pin_config) != ESP_OK) {
                Serial.println("Failed to set I2S Pins.");
                return;
        }
        delay(500);
}

void loop()
{
        int32_t rangelimit = 3000;
        Serial.print(rangelimit * -1);
        Serial.print(" ");
        Serial.print(rangelimit);
        Serial.print(" ");

        size_t bytes_read;
        if (i2s_read(I2S_NUM_0, g_i2s_buffer, BUFFER_LENGTH, &bytes_read, portMAX_DELAY) != ESP_OK) {
                Serial.println("Failed to read...");
                return;
        }

        int16_t samples_read = bytes_read / 8;
        float_t mean = 0.0f;
        for (int16_t i = 0; i < samples_read; i++) {
                mean += g_i2s_buffer[i];
        }
        mean /= samples_read;

        Serial.println(mean);
}