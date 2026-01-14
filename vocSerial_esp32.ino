// TVOC sensor (Winsen) via SoftwareSerial RX=0, TX=1, 9-byte packets with checksum

#include <Arduino.h>
#include <SoftwareSerial.h>

/* ===== TVOC (Winsen) via SoftwareSerial ===== */
static const int VOC_RX_PIN = 6;   // ESP32 RX  <- Sensor TX
static const int VOC_TX_PIN = 5;   // ESP32 TX  -> Sensor RX
static const uint32_t VOC_BAUD = 9600;

SoftwareSerial vocSerial(VOC_RX_PIN, VOC_TX_PIN);

/* ===== Packet parsing (9 bytes) ===== */
static uint8_t packet[9];
static uint8_t idx = 0;

static uint32_t totalBytes = 0;
static uint32_t goodPackets = 0;
static uint32_t badPackets  = 0;

static uint32_t lastStatsMs = 0;
static uint32_t lastBadPrintMs = 0;

static uint8_t calculateChecksum(const uint8_t *buf) {
  uint8_t sum = 0;
  for (int i = 1; i < 8; i++) sum += buf[i];
  return (uint8_t)((~sum) + 1);
}

static void printPacket(const uint8_t *buf) {
  Serial.print("Packet: ");
  for (int i = 0; i < 9; i++) {
    Serial.print("0x");
    if (buf[i] < 16) Serial.print("0");
    Serial.print(buf[i], HEX);
    Serial.print(i < 8 ? " " : "");
  }
  Serial.println();
}

static void handleByte(uint8_t b) {
  // Wait for header 0xFF
  if (idx == 0) {
    if (b != 0xFF) return;
    packet[idx++] = b;
    return;
  }

  packet[idx++] = b;

  // Packet complete
  if (idx >= 9) {
    idx = 0;

    uint8_t cs = calculateChecksum(packet);

    if (cs == packet[8]) {
      goodPackets++;

      uint16_t tvoc_ugm3 = ((uint16_t)packet[4] << 8) | packet[5];
      Serial.printf("TVOC: %u ug/m3\n", (unsigned)tvoc_ugm3);

      // Optional: show packet only when valid
      // printPacket(packet);

    } else {
      badPackets++;

      // Avoid spamming checksum errors
      if (millis() - lastBadPrintMs > 2000) {
        lastBadPrintMs = millis();
        Serial.println("[WARN] Checksum mismatch");
        printPacket(packet);
        Serial.printf("CS calc=0x%02X  CS pkt=0x%02X\n", cs, packet[8]);
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("=== TVOC Winsen Reader (SoftwareSerial RX=5 TX=6 @9600) ===");
  Serial.println("Wiring: Sensor TX -> GPIO5, Sensor RX -> GPIO6, GND common");
  Serial.println("----------------------------------------------------------");

  vocSerial.begin(VOC_BAUD);
}

void loop() {
  // Read all incoming bytes
  while (vocSerial.available() > 0) {
    uint8_t b = (uint8_t)vocSerial.read();
    totalBytes++;
    handleByte(b);
  }

  // Stats every 2 seconds (confirms if you are receiving anything)
  if (millis() - lastStatsMs > 2000) {
    lastStatsMs = millis();
    Serial.printf("[STATS] bytes=%lu  ok=%lu  bad=%lu\n",
                  (unsigned long)totalBytes,
                  (unsigned long)goodPackets,
                  (unsigned long)badPackets);
  }

  delay(2);
}
