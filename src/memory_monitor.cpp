#include "memory_monitor.h"
#include "config.h"

// Global memory info instance
MemoryInfo memoryInfo;

// Memory monitoring state
static uint32_t lastMemoryCheck = 0;
static bool warningPrinted = false;

void initMemoryMonitor() {
  // Initialize memory info structure
  memoryInfo.lastCheckTime = 0;
  memoryInfo.status = MEMORY_OK;
  
  // Get initial memory readings
  updateMemoryInfo();
  
  Serial.println(F("=== Memory Monitor Initialized ==="));
  printMemoryInfo();
}

void updateMemoryInfo() {
  uint32_t now = millis();
  
  // Skip if checked too recently (unless forced)
  if (now - memoryInfo.lastCheckTime < MEMORY_CHECK_INTERVAL_MS && memoryInfo.lastCheckTime != 0) {
    return;
  }
  
  // Update heap information
  memoryInfo.freeHeap = ESP.getFreeHeap();
  memoryInfo.totalHeap = ESP.getHeapSize();
  memoryInfo.maxAllocHeap = ESP.getMaxAllocHeap();
  memoryInfo.minFreeHeap = ESP.getMinFreeHeap();
  memoryInfo.heapUsagePercent = (uint8_t)(((memoryInfo.totalHeap - memoryInfo.freeHeap) * 100) / memoryInfo.totalHeap);
  
  // Update flash information
  memoryInfo.flashUsed = ESP.getSketchSize();
  memoryInfo.flashTotal = ESP.getFreeSketchSpace() + ESP.getSketchSize();
  memoryInfo.flashUsagePercent = (uint8_t)((memoryInfo.flashUsed * 100) / memoryInfo.flashTotal);
  
  // Update status
  memoryInfo.status = checkMemoryStatus();
  memoryInfo.lastCheckTime = now;
  
  // Handle alerts if needed
  handleMemoryAlert();
}

MemoryStatus checkMemoryStatus() {
  // Check heap usage first (more critical for runtime)
  if (memoryInfo.heapUsagePercent >= MEMORY_CRITICAL_THRESHOLD_PERCENT) {
    return MEMORY_CRITICAL;
  }
  
  // Check flash usage
  if (memoryInfo.flashUsagePercent >= MEMORY_CRITICAL_THRESHOLD_PERCENT) {
    return MEMORY_CRITICAL;
  }
  
  // Check warning thresholds
  if (memoryInfo.heapUsagePercent >= MEMORY_WARNING_THRESHOLD_PERCENT ||
      memoryInfo.flashUsagePercent >= MEMORY_WARNING_THRESHOLD_PERCENT) {
    return MEMORY_WARNING;
  }
  
  return MEMORY_OK;
}

void printMemoryInfo() {
  Serial.println(F("=== Memory Status ==="));
  
  // Heap information
  Serial.print(F("Heap Usage: "));
  Serial.print(memoryInfo.heapUsagePercent);
  Serial.print(F("% ("));
  Serial.print((memoryInfo.totalHeap - memoryInfo.freeHeap) / 1024);
  Serial.print(F("KB used, "));
  Serial.print(memoryInfo.freeHeap / 1024);
  Serial.println(F("KB free)"));
  
  Serial.print(F("Max Alloc: "));
  Serial.print(memoryInfo.maxAllocHeap / 1024);
  Serial.print(F("KB, Min Free: "));
  Serial.print(memoryInfo.minFreeHeap / 1024);
  Serial.println(F("KB"));
  
  // Flash information
  Serial.print(F("Flash Usage: "));
  Serial.print(memoryInfo.flashUsagePercent);
  Serial.print(F("% ("));
  Serial.print(memoryInfo.flashUsed / 1024);
  Serial.print(F("KB used, "));
  Serial.print((memoryInfo.flashTotal - memoryInfo.flashUsed) / 1024);
  Serial.println(F("KB free)"));
  
  // Status
  Serial.print(F("Status: "));
  switch (memoryInfo.status) {
    case MEMORY_OK:
      Serial.println(F("OK"));
      break;
    case MEMORY_WARNING:
      Serial.println(F("WARNING"));
      break;
    case MEMORY_CRITICAL:
      Serial.println(F("CRITICAL"));
      break;
  }
  Serial.println();
}

void printMemoryWarning() {
  Serial.println(F("⚠️  MEMORY WARNING ⚠️"));
  
  if (memoryInfo.heapUsagePercent >= MEMORY_WARNING_THRESHOLD_PERCENT) {
    Serial.print(F("Heap usage high: "));
    Serial.print(memoryInfo.heapUsagePercent);
    Serial.println(F("%"));
  }
  
  if (memoryInfo.flashUsagePercent >= MEMORY_WARNING_THRESHOLD_PERCENT) {
    Serial.print(F("Flash usage high: "));
    Serial.print(memoryInfo.flashUsagePercent);
    Serial.println(F("%"));
  }
  
  Serial.println(F("Consider reducing features or optimizing code."));
  Serial.println();
}

bool isMemoryLow() {
  updateMemoryInfo();
  return (memoryInfo.status == MEMORY_WARNING || memoryInfo.status == MEMORY_CRITICAL);
}

void handleMemoryAlert() {
  static uint32_t lastWarningTime = 0;
  uint32_t now = millis();
  
  // Print warnings/alerts with rate limiting (every 30 seconds max)
  if (memoryInfo.status == MEMORY_WARNING || memoryInfo.status == MEMORY_CRITICAL) {
    if (now - lastWarningTime > 30000 || lastWarningTime == 0) {
      if (memoryInfo.status == MEMORY_CRITICAL) {
        Serial.println(F("🚨 CRITICAL MEMORY ALERT 🚨"));
        Serial.println(F("System may become unstable!"));
      }
      printMemoryWarning();
      lastWarningTime = now;
    }
  }
  
  // Reset warning flag if memory status improved
  if (memoryInfo.status == MEMORY_OK) {
    warningPrinted = false;
  }
}