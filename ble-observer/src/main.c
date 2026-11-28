/*
 * BLE observer: prints every advertisement with a name starting with
 * the prefix below and a summary of all adverts every 5 s.
 */
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>

#define NAME_PREFIX "CH579"

static uint32_t total, hits;
static int8_t best = -127;

static bool ad_cb(struct bt_data *data, void *user_data)
{
	bool *found = user_data;

	if ((data->type == BT_DATA_NAME_COMPLETE || data->type == BT_DATA_NAME_SHORTENED) &&
	    data->data_len >= strlen(NAME_PREFIX) &&
	    memcmp(data->data, NAME_PREFIX, strlen(NAME_PREFIX)) == 0) {
		*found = true;
		return false;
	}
	return true;
}

static void scan_cb(const bt_addr_le_t *addr, int8_t rssi, uint8_t type,
		    struct net_buf_simple *ad)
{
	bool found = false;

	total++;
	bt_data_parse(ad, ad_cb, &found);
	if (found) {
		hits++;
		if (rssi > best) {
			best = rssi;
		}
		printk("HIT %s rssi=%d type=%u\n", NAME_PREFIX, rssi, type);
	}
}

int main(void)
{
	struct bt_le_scan_param p = {
		.type = BT_LE_SCAN_TYPE_PASSIVE,
		.options = BT_LE_SCAN_OPT_NONE,
		.interval = BT_GAP_SCAN_FAST_INTERVAL,
		.window = BT_GAP_SCAN_FAST_WINDOW,
	};

	printk("ble-observer start\n");
	printk("bt_enable=%d\n", bt_enable(NULL));
	printk("scan=%d\n", bt_le_scan_start(&p, scan_cb));
	for (;;) {
		k_sleep(K_SECONDS(5));
		printk("adv total=%u hits=%u best=%d\n", total, hits, best);
	}
	return 0;
}
