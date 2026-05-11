#include "ExtButton.h"

HardwareSerial SensorSerial(1);

static void Update_UI(JsonDocument& doc) {
    // Update label nilai sensor di Overview
    float temp = doc["temp"];
    float hum = doc["hum"];
    float ph = doc["ph"];
    int ec = doc["ec"];
    int n = doc["n"];
    int p = doc["p"];
    int k = doc["k"];
    
    char buf[16];

    snprintf(buf, sizeof(buf), "%.1f°", temp);
    lv_label_set_text(ui_TempValue, buf);
    lv_arc_set_value(ui_TempArc, (int)temp);
    if (temp >= 20.0 && temp < 32.0) {
      lv_obj_set_style_arc_color(ui_TempArc, lv_color_hex(0x10B981), LV_PART_INDICATOR | LV_STATE_DEFAULT); // Green
    } else if (temp >= 32.0) {
      lv_obj_set_style_arc_color(ui_TempArc, lv_color_hex(0xDC2626), LV_PART_INDICATOR | LV_STATE_DEFAULT); // Red
    } else {
      lv_obj_set_style_arc_color(ui_TempArc, lv_color_hex(0x3B82F6), LV_PART_INDICATOR | LV_STATE_DEFAULT); // Blue
    }

    snprintf(buf, sizeof(buf), "%.1f%%", hum);
    lv_label_set_text(ui_HumValue, buf);
    lv_arc_set_value(ui_HumArc, (int)hum);
    if (hum >= 40.0 && hum < 80.0) {
      lv_obj_set_style_arc_color(ui_HumArc, lv_color_hex(0x10B981), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else if (hum >= 80.0) {
      lv_obj_set_style_arc_color(ui_HumArc, lv_color_hex(0xDC2626), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else if (hum >= 30 && hum < 40) {
      lv_obj_set_style_arc_color(ui_HumArc, lv_color_hex(0xF59E0B), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else {
      lv_obj_set_style_arc_color(ui_HumArc, lv_color_hex(0xDC2626), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    }


    snprintf(buf, sizeof(buf), "%.1f", ph);
    lv_label_set_text(ui_pHValue, buf);
    if (ph >= 0  && ph < 0.75) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0xEF1C23), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 0.75  && ph < 1.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0xFF7B17), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 1.5  && ph < 2.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0xF4C714), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 2.5  && ph < 3.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0xF7E401), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 3.5  && ph < 4.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0xB8D434), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 4.5  && ph < 5.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x86C141), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xF59E0B), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 5.5  && ph < 6.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x51B94A), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 6.5  && ph < 7.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x36AA45), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 7.5  && ph < 8.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x24B46F), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xF59E0B), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 8.5  && ph < 9.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x0ABAB7), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 9.5  && ph < 10.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x4690CD), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 10.5  && ph < 11.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x3A54A1), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 11.5  && ph < 12.5) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x59509F), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ph >= 12.5  && ph < 13.25) {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x63459D), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else {
      lv_obj_set_style_bg_color(ui_pHPanel, lv_color_hex(0x422E83), LV_PART_MAIN | LV_STATE_DEFAULT);
      lv_obj_set_style_border_color(ui_pHPanel, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    }

    snprintf(buf, sizeof(buf), "%d uS/cm", ec);
    lv_label_set_text(ui_ECValue, buf);
    if (ec >= 200 && ec < 800) {
      lv_obj_set_style_outline_color(ui_ECValue, lv_color_hex(0xF59E0B), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ec >= 800 && ec < 1500) {
      lv_obj_set_style_outline_color(ui_ECValue, lv_color_hex(0x10B981), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else if (ec >= 1500) {
      lv_obj_set_style_outline_color(ui_ECValue, lv_color_hex(0xF59E0B), LV_PART_MAIN | LV_STATE_DEFAULT);
    } else {
      lv_obj_set_style_outline_color(ui_ECValue, lv_color_hex(0xDC2626), LV_PART_MAIN | LV_STATE_DEFAULT);
    }

    snprintf(buf, sizeof(buf), "%d mg/kg", n);
    lv_label_set_text(ui_NValue, buf);
    lv_bar_set_value(ui_NBar, n, LV_ANIM_OFF);
    if (n >= 40) {
      lv_obj_set_style_bg_color(ui_NBar, lv_color_hex(0x10B981), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else if (n >= 30 && n < 40) {
      lv_obj_set_style_bg_color(ui_NBar, lv_color_hex(0xF59E0B), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else {
      lv_obj_set_style_bg_color(ui_NBar, lv_color_hex(0xDC2626), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    }


    snprintf(buf, sizeof(buf), "%d mg/kg", p);
    lv_label_set_text(ui_PValue, buf);
    lv_bar_set_value(ui_PBar, p, LV_ANIM_OFF);
    if (p >= 20) {
      lv_obj_set_style_bg_color(ui_PBar, lv_color_hex(0x10B981), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else if (p >= 10 && p < 20) {
      lv_obj_set_style_bg_color(ui_PBar, lv_color_hex(0xF59E0B), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else {
      lv_obj_set_style_bg_color(ui_PBar, lv_color_hex(0xDC2626), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    }

    snprintf(buf, sizeof(buf), "%d mg/kg", k);
    lv_label_set_text(ui_KValue, buf);
    lv_bar_set_value(ui_KBar, k, LV_ANIM_OFF);
    if (k >= 30) {
      lv_obj_set_style_bg_color(ui_KBar, lv_color_hex(0x10B981), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else if (k >= 20 && k < 30) {
      lv_obj_set_style_bg_color(ui_KBar, lv_color_hex(0xF59E0B), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    } else {
      lv_obj_set_style_bg_color(ui_KBar, lv_color_hex(0xDC2626), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    }

    // Update jumlah pinpoint
    int total = doc["total_pinpoints"] | 0;
    lv_label_set_text_fmt(ui_PinpointValue, "%d", total);

    char time_buf[10];
    snprintf(time_buf, sizeof(time_buf), "%02d:%02d:%02d",
             datetime.hour, datetime.minute, datetime.second);
    lv_label_set_text(ui_PinpointTime, time_buf);

    Serial.println("UI updated from latest dataset entry");
}

static void Handle_TimeSync(JsonDocument& doc) {
    datetime_t t;
    t.year   = doc["year"];
    t.month  = doc["month"];
    t.day    = doc["day"];
    t.hour   = doc["hour"];
    t.minute = doc["minute"];
    t.second = doc["second"];
    t.dotw   = doc["dotw"];

    PCF85063_Set_All(t);
    Serial.printf("RTC synced: %04d-%02d-%02d %02d:%02d:%02d\n",
        t.year, t.month, t.day,
        t.hour, t.minute, t.second);
}

void ExtButton_Init() {
    SensorSerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);
    Serial.println("ExtButton Serial ready");
}

void ExtButton_Loop() {
    if (SensorSerial.available() > 0) {
        String raw = SensorSerial.readStringUntil('\n');
        raw.trim();

        DynamicJsonDocument doc(512);
        DeserializationError err = deserializeJson(doc, raw);
        if (err) {
            Serial.printf("JSON parse error: %s\n", err.c_str());
            return;
        }

        const char* type = doc["type"];

        if (strcmp(type, "time_sync") == 0) {
            Handle_TimeSync(doc);
        }
        else if (strcmp(type, "sensor_data") == 0) {
            Update_UI(doc);
        }
    }
}