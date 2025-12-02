#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <stdio.h>
#include <zephyr/drivers/gpio.h>

#define TEMPERATURE_THRESHOLD 23

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)

/*
 * A build error on this line means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int main(void)
{
    const struct device *const mcp = DEVICE_DT_GET(DT_ALIAS(my_mcp9808));
	int rc;

    // Check if the MCP9808 is found
	if (mcp == NULL) {
		printf("MCP9808 not found.\n");
		return 0;
	}

    // Check if the MCP9808 has been initialized (init function called)
	if (!device_is_ready(mcp)) {
		printf("Device %s is not ready.\n", mcp->name);
		return 0;
	}

    int ret;

	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

    while(1)
    {
        struct sensor_value tmp;

        // Fetch the temperature value from the sensor into the device's data structure
        rc = sensor_sample_fetch(mcp);
        if (rc != 0) {
            printf("Sample fetch error: %d\n", rc);
            return 0;
        }

        // Copy the temperature value from the device's data structure into the tmp struct
        rc = sensor_channel_get(mcp, SENSOR_CHAN_AMBIENT_TEMP, &tmp);
        if (rc != 0) {
            printf("Channel get error: %d\n", rc);
            return 0;
        }

        // Print the temperature value
        printf("Temperature: %d.%06d\n", tmp.val1, tmp.val2);
        
        if(tmp.val1 > TEMPERATURE_THRESHOLD)
        {
            gpio_pin_set_dt(&led, 0);
        }
        else {
            gpio_pin_set_dt(&led, 1);
        }

        // Sleep for 1 second
        k_sleep(K_SECONDS(1));
    }
}