#include <KiwisIoT.h>

// Wi-Fi configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT topic
const char* topic = "YOUR_KIWISIOT_TOPIC";

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// IR sensor pin
#define IR_SENSOR D5

// Many IR modules detect objects when OUT becomes LOW.
// Change to HIGH if your module behaves differently.
#define OBJECT_ACTIVE LOW

// Detection timing
const unsigned long debounceTime = 500;
const unsigned long activityTimeout = 5000;

// Analytics timing
const unsigned long rateInterval = 60000;
const unsigned long hourlyInterval = 3600000;
const unsigned long sendInterval = 1000;

// Production counters
unsigned long totalProduction = 0;
unsigned long hourlyProduction = 0;

unsigned long lastDetectionTime = 0;
unsigned long lastAcceptedDetection = 0;

// Analytics timing variables
unsigned long rateWindowStart = 0;
unsigned long hourlyWindowStart = 0;
unsigned long lastSendTime = 0;

unsigned long rateWindowCount = 0;

// Production rate
float productionRate = 0.0;

// Production state
bool productionActive = false;

void setup() {

  Serial.begin(115200);

  pinMode(IR_SENSOR, INPUT);

  unsigned long currentTime = millis();

  rateWindowStart = currentTime;
  hourlyWindowStart = currentTime;
  lastSendTime = currentTime;

  kiwisiot.begin();

  Serial.println("Production Data Analytics Started");
}

void loop() {

  // Maintain KiwisIoT communication
  kiwisiot.run();

  unsigned long currentTime = millis();

  // Read IR sensor
  int sensorValue = digitalRead(IR_SENSOR);

  // Detect a new product
  if (sensorValue == OBJECT_ACTIVE) {

    if (currentTime - lastAcceptedDetection >= debounceTime) {

      totalProduction++;
      hourlyProduction++;
      rateWindowCount++;

      lastAcceptedDetection = currentTime;
      lastDetectionTime = currentTime;

      productionActive = true;

      Serial.print("Product Detected: ");
      Serial.println(totalProduction);
    }
  }

  // Update production activity status
  productionActive =
    (totalProduction > 0) &&
    (currentTime - lastDetectionTime <= activityTimeout);

  // Calculate production rate every 60 seconds
  if (currentTime - rateWindowStart >= rateInterval) {

    productionRate =
      (rateWindowCount * 60000.0) /
      (currentTime - rateWindowStart);

    rateWindowCount = 0;
    rateWindowStart = currentTime;
  }

  // Reset hourly production counter every hour
  if (currentTime - hourlyWindowStart >= hourlyInterval) {

    hourlyProduction = 0;
    hourlyWindowStart = currentTime;
  }

  // Prepare production status
  String productionStatus;

  if (productionActive) {

    productionStatus = "PRODUCTION ACTIVE";

  } else {

    productionStatus = "WAITING";
  }

  // Send information to KiwisIoT
  if (currentTime - lastSendTime >= sendInterval) {

    lastSendTime = currentTime;

    // Channel 0: Total production
    kiwisiot.send("0", (int)totalProduction);

    // Channel 1: Production rate
    kiwisiot.send("1", productionRate);

    // Channel 2: Hourly production
    kiwisiot.send("2", (int)hourlyProduction);

    // Channel 3: Production status
    kiwisiot.send("3", productionStatus);

    // Serial Monitor output
    Serial.println("-----------------------");

    Serial.print("Total Production: ");
    Serial.println(totalProduction);

    Serial.print("Production Rate: ");
    Serial.print(productionRate);
    Serial.println(" products/min");

    Serial.print("Hourly Production: ");
    Serial.println(hourlyProduction);

    Serial.print("Production Status: ");
    Serial.println(productionStatus);
  }
}