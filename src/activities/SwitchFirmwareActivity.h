#ifndef SWITCH_FIRMWARE_ACTIVITY_H
#define SWITCH_FIRMWARE_ACTIVITY_H

#include "Activity.h"
#include "esp_ota_ops.h"

class SwitchFirmwareActivity : public Activity {
public:
    using Activity::Activity;

    void onStart() override {
        // Al entrar, mostramos un mensaje de confirmación o procedemos
        renderer.clear(UI_BACKGROUND_COLOR);
        renderer.drawText(10, 50, "Cambiando a App1...", fontIds::UBUNTU_12_BOLD);
        renderer.display();
        
        switchToApp1();
    }

private:
    void switchToApp1() {
        const esp_partition_t *partition = esp_partition_find_first(
            ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_1, NULL);

        if (partition != nullptr) {
            if (esp_ota_set_boot_partition(partition) == ESP_OK) {
                delay(1000);
                esp_restart();
            }
        }
        // Si falla, volvemos atrás
        activityManager.popActivity();
    }
};

#endif
