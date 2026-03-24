#define ENABLE_LEGACY_TOKEN
#define ENABLE_DATABASE

#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>

#define WIFI_SSID "12C3B"
#define WIFI_PASSWORD "12c3b1720"
#define DATABASE_SECRET "ItfouPP2RaipxH5S8XZViQXU4dwunfAuCCTQ59dj"
#define DATABASE_URL "https://vending-7b5e5-default-rtdb.asia-southeast1.firebasedatabase.app"

void processData(AsyncResult &aResult);
LegacyToken dbSecret(DATABASE_SECRET);
WiFiClientSecure ssl_client;
using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);
FirebaseApp app;
RealtimeDatabase Database;

void setup() {
    Serial.begin(115200);

    Serial.setRxBufferSize(1024); 

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) delay(500);
    
    ssl_client.setInsecure();
    ssl_client.setBufferSizes(4096, 1024);

    initializeApp(aClient, app, getAuth(dbSecret));
    app.getApp<RealtimeDatabase>(Database);
    Database.url(DATABASE_URL);
}

void loop() {
    app.loop(); 

    while (Serial.available()) {
        
        String line = Serial.readStringUntil('\n'); 
        line.trim(); 

        if (line.length() == 0) continue;

        if (line.startsWith("ENV:")) {
            line.remove(0, 4); 
            int commaIndex = line.indexOf(',');
            
            if (commaIndex > 0) {
                String tempStr = line.substring(0, commaIndex);
                String humiStr = line.substring(commaIndex + 1);
                
                if (tempStr.length() > 0 && humiStr.length() > 0) {
                    float temp = tempStr.toInt() / 10.0;
                    float humi = humiStr.toInt() / 10.0;
                    
                    Database.set<float>(aClient, "/sensor/temp", temp, processData, "set_temp");
                    Database.set<float>(aClient, "/sensor/humi", humi, processData, "set_humi");
                }
            }
        }
        
        else if (line.startsWith("STK:")) { 
            line.remove(0, 4); // Xóa "STK:"
            int commaIndex = line.indexOf(',');
            
            if (commaIndex > 0) {
                String idStr = line.substring(0, commaIndex);
                String qtyStr = line.substring(commaIndex + 1);
                
                if (idStr.length() > 0 && qtyStr.length() > 0) {
                    int itemID = idStr.toInt();
                    int itemQty = qtyStr.toInt();
                    
                    String path = "/vending_machine/item_" + String(itemID);
                    Database.set<int>(aClient, path, itemQty, processData, "stock");
                }
            }
        }
    }
}

void processData(AsyncResult &aResult) {
}