#include <BLEDevice.h>     // Core BLE functionality
#include <BLEUtils.h>      // Utility functions for BLE
#include <BLEScan.h>       // BLE scanning functions

// Duration of each scan (in seconds)
int scanTime = 5;

// Pointer to BLE scanner object
BLEScan* pBLEScan;

// -----------------------------
// Distance estimation parameters
// -----------------------------

// RSSI value (in dBm) measured at 1 meter distance
// This MUST be calibrated for better accuracy
int txPower = -59;

// Environmental factor (path-loss exponent)
// 2.0 = open space
// 2.5–4.0 = indoors (walls, obstacles)
float n = 2.5;


// ----------------------------------------
// Function: estimateDistance
// Converts RSSI → estimated distance (meters)
// ----------------------------------------
float estimateDistance(int rssi) {
  /*
    Formula:
    distance = 10 ^ ((txPower - RSSI) / (10 * n))

    Explanation:
    - Stronger signal (less negative RSSI) → smaller distance
    - We compare current RSSI with reference RSSI at 1 meter
  */
  return pow(10.0, ((float)(txPower - rssi)) / (10 * n));
}


// ----------------------------------------------------
// Custom callback class triggered for each BLE device
// ----------------------------------------------------
class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {

  // This function runs EVERY TIME a BLE device is detected
  void onResult(BLEAdvertisedDevice advertisedDevice) {

    // Get signal strength of detected device
    int rssi = advertisedDevice.getRSSI();

    // Estimate distance based on RSSI
    float distance = estimateDistance(rssi);

    // -------------------------
    // Print device information
    // -------------------------

    Serial.println("Device found:");

    // Device name (may be empty if not advertised)
    Serial.print("  Name: ");
    Serial.println(advertisedDevice.getName().c_str());

    // MAC address (unique identifier)
    Serial.print("  Address: ");
    Serial.println(advertisedDevice.getAddress().toString().c_str());

    // Signal strength (RSSI)
    Serial.print("  RSSI (dBm): ");
    Serial.println(rssi);

    // Estimated distance (VERY approximate!)
    Serial.print("  Estimated distance (meters): ");
    Serial.println(distance);

    Serial.println("-----------------------");
  }
};


// -------------------------
// Arduino setup() function
// Runs once at startup
// -------------------------
void setup() {

  // Start serial communication (for debugging/output)
  Serial.begin(115200);
  Serial.println("Starting BLE scan...");

  // Initialize BLE (no device name needed for scanning)
  BLEDevice::init("");

  // Create a BLE scanner object
  pBLEScan = BLEDevice::getScan();

  // Attach our custom callback class
  // This tells ESP32 what to do when devices are found
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());

  // Enable active scanning:
  // - Sends scan requests to devices
  // - Gets more data but uses more power
  pBLEScan->setActiveScan(true);

  // Scan interval (ms) - how often to scan
  pBLEScan->setInterval(100);

  // Scan window (ms) - how long scanner listens during interval
  // Should be <= interval
  pBLEScan->setWindow(99);
}


// -------------------------
// Arduino loop() function
// Runs repeatedly
// -------------------------
void loop() {

  // Start scanning for BLE devices
  // false = do not stop scan early when device found
  BLEScanResults* foundDevices = pBLEScan->start(scanTime, false);

  // Print number of devices found during this scan
  Serial.print("Devices found: ");
  Serial.println(foundDevices->getCount());

  // Clear results from memory to avoid memory overflow
  pBLEScan->clearResults();

  // Wait before starting next scan cycle
  delay(2000);
}