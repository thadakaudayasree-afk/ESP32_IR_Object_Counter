
#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "driver/i2c_master.h"

#include "esp_log.h"
#include "esp_err.h"

// ---------------- PIN CONFIGURATION ----------------

#define IR_SENSOR_GPIO GPIO_NUM_27
#define LED_GPIO       GPIO_NUM_19

#define OLED_SDA_GPIO  GPIO_NUM_21
#define OLED_SCL_GPIO  GPIO_NUM_22

#define OLED_ADDRESS   0x3C
#define OLED_WIDTH     128
#define OLED_HEIGHT    64

#define DEBOUNCE_MS    60

static const char *TAG = "IR_COUNTER";

// ---------------- OLED VARIABLES ----------------

static i2c_master_bus_handle_t i2c_bus;
static i2c_master_dev_handle_t oled_device;

static uint8_t framebuffer[OLED_WIDTH * OLED_HEIGHT / 8];

// ---------------- FONT ----------------
// 5 columns per character, 7 pixels high.

static const uint8_t font[][5] = {
    [0] = {0x3E,0x51,0x49,0x45,0x3E}, // 0
    [1] = {0x00,0x42,0x7F,0x40,0x00}, // 1
    [2] = {0x42,0x61,0x51,0x49,0x46}, // 2
    [3] = {0x21,0x41,0x45,0x4B,0x31}, // 3
    [4] = {0x18,0x14,0x12,0x7F,0x10}, // 4
    [5] = {0x27,0x45,0x45,0x45,0x39}, // 5
    [6] = {0x3C,0x4A,0x49,0x49,0x30}, // 6
    [7] = {0x01,0x71,0x09,0x05,0x03}, // 7
    [8] = {0x36,0x49,0x49,0x49,0x36}, // 8
    [9] = {0x06,0x49,0x49,0x29,0x1E}, // 9
};

static const uint8_t letter_I[5] = {
    0x00,0x41,0x7F,0x41,0x00
};

static const uint8_t letter_R[5] = {
    0x7F,0x09,0x19,0x29,0x46
};

static const uint8_t letter_C[5] = {
    0x3E,0x41,0x41,0x41,0x22
};

static const uint8_t letter_O[5] = {
    0x3E,0x41,0x41,0x41,0x3E
};

static const uint8_t letter_U[5] = {
    0x3F,0x40,0x40,0x40,0x3F
};

static const uint8_t letter_N[5] = {
    0x7F,0x02,0x04,0x08,0x7F
};

static const uint8_t letter_T[5] = {
    0x01,0x01,0x7F,0x01,0x01
};

// ---------------- OLED LOW-LEVEL FUNCTIONS ----------------

static esp_err_t oled_command(uint8_t command)
{
    uint8_t data[2] = {0x00, command};

    return i2c_master_transmit(
        oled_device, data, sizeof(data), 1000
    );
}

static esp_err_t oled_data(const uint8_t *data, size_t length)
{
    uint8_t buffer[129];

    while (length > 0)
    {
        size_t chunk = length > 128 ? 128 : length;

        buffer[0] = 0x40;
        memcpy(&buffer[1], data, chunk);

        esp_err_t err = i2c_master_transmit(
            oled_device, buffer, chunk + 1, 1000
        );

        if (err != ESP_OK)
            return err;

        data += chunk;
        length -= chunk;
    }

    return ESP_OK;
}

// ---------------- OLED INITIALIZATION ----------------

static esp_err_t oled_init(void)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = OLED_SDA_GPIO,
        .scl_io_num = OLED_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true
    };

    ESP_ERROR_CHECK(
        i2c_new_master_bus(&bus_config, &i2c_bus)
    );

    i2c_device_config_t device_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = OLED_ADDRESS,
        .scl_speed_hz = 100000
    };

    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(
            i2c_bus, &device_config, &oled_device
        )
    );

    const uint8_t commands[] = {
        0xAE,
        0xD5, 0x80,
        0xA8, 0x3F,
        0xD3, 0x00,
        0x40,
        0x8D, 0x14,
        0x20, 0x00,
        0xA1,
        0xC8,
        0xDA, 0x12,
        0x81, 0x7F,
        0xD9, 0xF1,
        0xDB, 0x40,
        0xA4,
        0xA6,
        0xAF
    };

    for (size_t i = 0; i < sizeof(commands); i++)
    {
        ESP_ERROR_CHECK(oled_command(commands[i]));
    }

    ESP_LOGI(TAG, "OLED initialized");

    return ESP_OK;
}

// ---------------- DRAWING FUNCTIONS ----------------

static void clear_screen(void)
{
    memset(framebuffer, 0, sizeof(framebuffer));
}

static void draw_pixel(int x, int y)
{
    if (x < 0 || x >= OLED_WIDTH ||
        y < 0 || y >= OLED_HEIGHT)
        return;

    int index = x + (y / 8) * OLED_WIDTH;

    framebuffer[index] |= (1 << (y % 8));
}

static const uint8_t *get_character(char c)
{
    if (c >= '0' && c <= '9')
        return font[c - '0'];

    switch (c)
    {
        case 'I': return letter_I;
        case 'R': return letter_R;
        case 'C': return letter_C;
        case 'O': return letter_O;
        case 'U': return letter_U;
        case 'N': return letter_N;
        case 'T': return letter_T;
        default: return NULL;
    }
}

static void draw_text(int x, int y, const char *text)
{
    while (*text)
    {
        if (*text == ' ')
        {
            x += 6;
            text++;
            continue;
        }

        const uint8_t *character = get_character(*text);

        if (character != NULL)
        {
            for (int col = 0; col < 5; col++)
            {
                for (int row = 0; row < 7; row++)
                {
                    if (character[col] & (1 << row))
                        draw_pixel(x + col, y + row);
                }
            }
        }

        x += 6;
        text++;
    }
}

static void oled_update(void)
{
    for (int page = 0; page < 8; page++)
    {
        ESP_ERROR_CHECK(oled_command(0xB0 + page));
        ESP_ERROR_CHECK(oled_command(0x00));
        ESP_ERROR_CHECK(oled_command(0x10));

        ESP_ERROR_CHECK(
            oled_data(
                &framebuffer[page * OLED_WIDTH],
                OLED_WIDTH
            )
        );
    }
}

static void display_count(int count)
{
    char count_text[12];

    snprintf(count_text, sizeof(count_text), "%d", count);

    clear_screen();

    draw_text(20, 8, "IR COUNTER");
    draw_text(20, 28, "COUNT");
    draw_text(20, 45, count_text);

    oled_update();
}

// ---------------- MAIN APPLICATION ----------------

void app_main(void)
{
    ESP_LOGI(TAG, "Starting IR Object Counter");

    // Configure IR sensor as input.

    gpio_config_t ir_config = {
        .pin_bit_mask = (1ULL << IR_SENSOR_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&ir_config));

    // Configure external LED as output.

    gpio_config_t led_config = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&led_config));

    // Initialize OLED.

    ESP_ERROR_CHECK(oled_init());

    int object_count = 0;

    int stable_state = gpio_get_level(IR_SENSOR_GPIO);
    int previous_reading = stable_state;

    int stable_time = 0;

    display_count(object_count);

    ESP_LOGI(TAG, "Object counter is ready");

    while (1)
    {
        int reading = gpio_get_level(IR_SENSOR_GPIO);

        if (reading != previous_reading)
        {
            previous_reading = reading;
            stable_time = 0;
        }
        else
        {
            stable_time += 20;

            if (stable_time >= DEBOUNCE_MS &&
                stable_state != reading)
            {
                stable_state = reading;

                // Common HW-201 behaviour:
                // LOW means object detected.

                if (stable_state == 0)
                {
                    object_count++;

                    gpio_set_level(LED_GPIO, 1);

                    display_count(object_count);

                    ESP_LOGI(
                        TAG,
                        "OBJECT DETECTED! Count = %d",
                        object_count
                    );
                }
                else
                {
                    gpio_set_level(LED_GPIO, 0);

                    ESP_LOGI(TAG, "NO OBJECT");
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
