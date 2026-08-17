#include <Arduino.h>
#include <SPIFFS.h>

#include "wifi_eduroam.h"
#include "wifi_credentials.h"

#include "esp_wifi.h"
#include "esp_wpa2.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"
#include "nvs_flash.h"

static const char *TAG = "EDUROAM";
static esp_netif_t *sta_netif = NULL;

static EventGroupHandle_t wifi_event_group;
const int CONNECTED_BIT = BIT0;


static void event_handler(void *arg, esp_event_base_t event_base,
                          int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
        ESP_LOGI(TAG, "WiFi started, connecting...");
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGW(TAG, "Disconnected, retrying...");
        esp_wifi_connect();
        xEventGroupClearBits(wifi_event_group, CONNECTED_BIT);
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        xEventGroupSetBits(wifi_event_group, CONNECTED_BIT);
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;

        ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
    }
}


void wifi_init()
{
    Serial.println("Initializing NVS...");
    if (nvs_flash_init() != ESP_OK) {
        Serial.println("NVS init failed, erasing...");
        nvs_flash_erase();
        nvs_flash_init();
    }

    Serial.println("Initializing SPIFFS...");
    SPIFFS.begin(true);

    // Load CA certificate from SPIFFS
    File f = SPIFFS.open(WIFI_CA_PATH, "r");
    uint8_t *ca_buf = NULL;
    size_t ca_size = 0;

    if (f) {
        ca_size = f.size();
        ca_buf = (uint8_t *)malloc(ca_size);
        f.read(ca_buf, ca_size);
        f.close();
        Serial.println("Loaded CA certificate.");
    } else {
        Serial.println("CA certificate NOT found! Continuing without it (not secure).");
    }

    // Initialize TCP/IP and event loop
    esp_netif_init();
    esp_event_loop_create_default();

    sta_netif = esp_netif_create_default_wifi_sta();

    wifi_event_group = xEventGroupCreate();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL);

    wifi_config_t wifi_config = {};
    strcpy((char *)wifi_config.sta.ssid, WIFI_SSID);

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);

    // WPA2 Enterprise setup
    esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)WIFI_IDENTITY, strlen(WIFI_IDENTITY));
    esp_wifi_sta_wpa2_ent_set_username((uint8_t *)WIFI_USERNAME, strlen(WIFI_USERNAME));
    esp_wifi_sta_wpa2_ent_set_password((uint8_t *)WIFI_PASSWORD, strlen(WIFI_PASSWORD));

    if (ca_buf && ca_size > 0) {
        esp_wifi_sta_wpa2_ent_set_ca_cert(ca_buf, ca_size);
    }

    esp_wpa2_config_t config = WPA2_CONFIG_INIT_DEFAULT();
    esp_wifi_sta_wpa2_ent_enable(&config);

    Serial.println("Starting WiFi STA…");
    esp_wifi_start();

    Serial.println("Waiting for IP...");
    xEventGroupWaitBits(wifi_event_group, CONNECTED_BIT, false, true, portMAX_DELAY);

    Serial.println("Connected to eduroam!");
}

void wifi_status()
{
    wifi_ap_record_t info;
    if (esp_wifi_sta_get_ap_info(&info) == ESP_OK) {
        Serial.printf("Connected to: %s, RSSI: %d\n", info.ssid, info.rssi);
    } else {
        Serial.println("WiFi not connected.");
    }
}
