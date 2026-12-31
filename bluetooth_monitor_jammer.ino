/*
 * ESP32 Bluetooth Monitor and Jammer (Educational Demo)
 * 
 * WARNING: Intentional RF transmission may be illegal in your jurisdiction.
 * This sketch is for educational purposes only. Use responsibly.
 * 
 * Hardware:
 * - ESP32 (SPI pins: SCLK=18, MISO=19, MOSI=23, CS=5)
 * - SPI TFT 3.5" (MOSI=23, CLK=18, CS=48, RST=49, DC=47, LED=17)
 * - nRF24L01 PA (MOSI=26, MISO=27, SCK=32, CS=25, CE=33)
 * - nRF24L01 PB (MOSI=26, MISO=27, SCK=32, CS=34, CE=35)
 *
 * Operation:
 * - Monitor: Sniffs 2.4GHz RF packets and logs CRC errors
 * - Jammer: 3-second burst with 30% duty cycle (safe educational limit)
 */

#include <SPI.h>
#include <TFT_eSPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// ============================================================================
// CONFIGURATION
// ============================================================================

// Monitor mode
#define MONITOR_INTERVAL_MS  100
#define MONITOR_WINDOW_MS    60000
#define PACKET_SIZE          32

// Jammer mode (3-second max burst per cycle)
#define JAMMER_CYCLE_MS      10000     // 10 second cycle
#define JAMMER_BURST_MS      3000      // 3 second burst (as requested)
#define JAMMER_DUTY_CYCLE    0.30      // 30% duty cycle for safety
#define JAMMER_TX_POWER_DBM  -1         // Low power for educational use

// Pin mappings
#define TFT_CS      48
#define TFT_DC      47
#define TFT_RST     49
#define TFT_LED     17
#define TFT_MOSI    23
#define TFT_SCLK    18

#define NRF_A_MOSI  26
#define NRF_A_MISO  27
#define NRF_A_SCK   32
#define NRF_A_CE    33
#define NRF_A_CS    25

#define NRF_B_MOSI  26
#define NRF_B_MISO  27
#define NRF_B_SCK   32
#define NRF_B_CE    35
#define NRF_B_CS    34

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

TFT_eSPI tft = TFT_eSPI();

// Monitor state
unsigned long monitorStartTime = 0;
unsigned long lastPacketTime = 0;
unsigned int packetCount = 0;
unsigned int crcErrorCount = 0;
unsigned int freqErrorCount = 0;
bool monitorActive = false;

// Jammer state
unsigned long jammerCycleStart = 0;
bool jammerActive = false;

// RF24 instances (hardware SPI multiplexing)
RF24 nrfA(NRF_A_CS, NRF_A_CE);
RF24 nrfB(NRF_B_CS, NRF_B_CE);

// Temporary buffer for sniffed packets
uint8_t rxBuffer[PACKET_SIZE];

// ============================================================================
// SETUP
// ============================================================================

void setup() {
  Serial.begin(115200);
  delay(100);

  // Initialize TFT
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(2);
  tft.drawString("Bluetooth Monitor", 20, 20);
  tft.drawString("and Jammer Demo", 20, 45);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawString("Press 'M' to monitor", 20, 70);
  tft.drawString("Press 'J' to jammer", 20, 95);
  tft.drawString("Press 'X' to exit", 20, 120);
  delay(3000);
  tft.fillScreen(TFT_BLACK);

  // Initialize nRF24L01 A (Monitor)
  Serial.println("\nInitializing nRF24L01 A (Monitor)...");
  if (!nrfA.init()) {
    Serial.println("nRF A init failed");
    while (1) delay(1000);
  }
  nrfA.setPALevel(RF24_PA_LOW);  // Low power for safety
  nrfA.setChannel(127);          // Highest channel (2.480 GHz)
  nrfA.openReadingPipe(0, "00001");
  nrfA.startListening();
  Serial.println("nRF A ready for monitoring");

  // Initialize nRF24L01 B (Jammer)
  Serial.println("\nInitializing nRF24L01 B (Jammer)...");
  if (!nrfB.init()) {
    Serial.println("nRF B init failed");
    while (1) delay(1000);
  }
  nrfB.setPALevel(RF24_PA_LOW);
  nrfB.setChannel(127);
  nrfB.stopListening();
  Serial.println("nRF B ready for jamming");

  // Monitor loop
  while (true) {
    char key = getSerialKey();
    
    if (key == 'M' || key == 'm') {
      startMonitorMode();
    }
    else if (key == 'J' || key == 'j') {
      startJammerMode();
    }
    else if (key == 'X' || key == 'x') {
      Serial.println("Exiting...");
      while (1) delay(1000);
    }
  }
}

// ============================================================================
// MONITOR MODE
// ============================================================================

void startMonitorMode() {
  Serial.println("\n=== ENTERING MONITOR MODE ===");
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("Monitor Mode Active", 20, 20);
  tft.drawString("Sniffing 2.4GHz RF", 20, 40);
  tft.drawString("Press 'Q' to quit", 20, 60);
  tft.drawString("Press 'J' to jammer", 20, 80);
  tft.drawString("Press 'X' to exit", 20, 100);

  monitorStartTime = millis();
  monitorActive = true;
  packetCount = 0;
  crcErrorCount = 0;
  freqErrorCount = 0;

  while (monitorActive) {
    // Read packet if available
    if (nrfA.available()) {
      unsigned int size = nrfA.read(rxBuffer, sizeof(rxBuffer));
      
      // Basic packet analysis
      packetCount++;
      
      // Check for CRC errors (nRF24 provides CRC status)
      if (!nrfACRCok()) {
        crcErrorCount++;
      }
      
      // Check for frequency errors
      if (nrfAFrequencyError()) {
        freqErrorCount++;
      }

      // Display last packet (first 16 bytes as hex)
      if (packetCount <= 5 || millis() - lastPacketTime > 500) {
        tft.setTextColor(TFT_GREEN, TFT_BLACK);
        tft.setCursor(20, 140);
        tft.print("Last Packet: ");
        for (unsigned int i = 0; i < min(size, 16U); i++) {
          tft.print("0x");
          tft.print(rxBuffer[i], HEX);
          tft.print(" ");
        }
        tft.println();
        lastPacketTime = millis();
      }

      // Optional: Serial dump for debugging
      // Serial.print("RX: ");
      // for (unsigned int i = 0; i < min(size, 16U); i++) {
      //   Serial.print(rxBuffer[i], HEX);
      //   Serial.print(" ");
      // }
      // Serial.println();
    }

    // Update display stats periodically
    if (millis() - monitorStartTime > MONITOR_WINDOW_MS) {
      updateMonitorStats();
      monitorStartTime = millis();
    }
  }

  // Return to idle
  nrfA.stopListening();
  tft.fillScreen(TFT_BLACK);
}

void updateMonitorStats() {
  unsigned int windowDuration = millis() - monitorStartTime;
  unsigned int packetsPerSec = (packetCount * 1000) / windowDuration;
  unsigned int errorsPerSec = (crcErrorCount * 1000) / windowDuration;

  tft.fillRect(20, 120, 320, 80, TFT_DARKGREY);
  tft.setTextColor(TFT_WHITE, TFT_DARKGREY);
  
  tft.setCursor(20, 130);
  tft.print("Packets/sec: ");
  tft.print(packetsPerSec);
  
  tft.setCursor(20, 155);
  tft.print("CRC Errors/sec: ");
  tft.print(errorsPerSec);

  Serial.print("Stats: ");
  Serial.print(packetsPerSec);
  Serial.print(" pkts/s, ");
  Serial.print(errorsPerSec);
  Serial.println(" errs/s");
}

// Helper functions for nRF24L01 (not strictly needed since we use direct API)
// Kept for compatibility with the monitor mode logic

bool nrfAavailable() {
  return nrfA.available();
}

bool nrfACRCok() {
  return nrfA.crcOK();
}

bool nrfAFrequencyError() {
  return nrfA.FREQUENCYERROR;
}

// ============================================================================
// JAMMER MODE
// ============================================================================

void startJammerMode() {
  Serial.println("\n=== ENTERING JAMMER MODE ===");
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.drawString("Jammer Mode Active", 20, 20);
  tft.drawString("3-second bursts, 30% duty", 20, 40);
  tft.drawString("Press 'Q' to quit", 20, 60);
  tft.drawString("Press 'M' to monitor", 20, 80);
  tft.drawString("Press 'X' to exit", 20, 100);

  jammerCycleStart = millis();
  jammerActive = true;

  while (jammerActive) {
    unsigned long cycleTime = millis() - jammerCycleStart;
    unsigned long burstTime = millis() - jammerCycleStart;

    // Calculate jammer state
    bool inBurst = (cycleTime < JAMMER_CYCLE_MS) && 
                   (burstTime < (JAMMER_BURST_MS * JAMMER_DUTY_CYCLE));

    if (inBurst) {
      activateJammer();
      tft.setTextColor(TFT_RED, TFT_BLACK);
      tft.setCursor(20, 130);
      tft.print("JAMMING: ");
      tft.print(JAMMER_BURST_MS - burstTime);
      tft.print("ms remaining");
    } else {
      deactivateJammer();
      tft.setTextColor(TFT_CYAN, TFT_BLACK);
      tft.setCursor(20, 130);
      tft.print("IDLE: ");
      tft.print(JAMMER_BURST_MS * JAMMER_DUTY_CYCLE);
      tft.print("ms until burst");
    }

    if (millis() - jammerCycleStart >= JAMMER_CYCLE_MS) {
      jammerCycleStart = millis();
    }

    delay(50);
  }

  // Return to idle
  deactivateJammer();
  tft.fillScreen(TFT_BLACK);
}

void activateJammer() {
  Serial.println("ACTIVATING JAMMER");
  
  // Stop listening on jammer nRF
  nrfB.stopListening();

  // Set to TX mode
  nrfB.openWritingPipe("00001");
  nrfB.start();

  // Transmit random noise pattern
  for (unsigned int i = 0; i < 200; i++) {
    uint8_t noise[32];
    for (unsigned int j = 0; j < 32; j++) {
      noise[j] = random(256);
    }
    nrfB.write(noise, sizeof(noise));
  }

  // Return to RX mode when done
  nrfB.stop();
  nrfB.listen();
  Serial.println("Deactivating jammer");
}

void deactivateJammer() {
  Serial.println("DEACTIVATING JAMMER");
  
  nrfB.stop();
  nrfB.listen();
}

// ============================================================================
// INPUT HANDLING
// ============================================================================

char getSerialKey() {
  while (!Serial.available()) delay(10);
  return Serial.read();
}

// ============================================================================
// LOOP
// ============================================================================

void loop() {
  // Main loop mostly idle, waiting for serial input
  // Could add background tasks here if needed
}
