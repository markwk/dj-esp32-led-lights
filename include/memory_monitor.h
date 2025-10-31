#pragma once

#include <Arduino.h>

// Memory monitoring thresholds
#define MEMORY_WARNING_THRESHOLD_PERCENT 80
#define MEMORY_CRITICAL_THRESHOLD_PERCENT 90
#define MEMORY_CHECK_INTERVAL_MS 5000  // Check every 5 seconds

// Memory status enum
enum MemoryStatus {
  MEMORY_OK,
  MEMORY_WARNING,
  MEMORY_CRITICAL
};

// Memory info structure
struct MemoryInfo {
  uint32_t freeHeap;
  uint32_t totalHeap;
  uint32_t maxAllocHeap;
  uint32_t minFreeHeap;
  uint8_t heapUsagePercent;
  uint32_t flashUsed;
  uint32_t flashTotal;
  uint8_t flashUsagePercent;
  MemoryStatus status;
  uint32_t lastCheckTime;
};

// Global memory info
extern MemoryInfo memoryInfo;

// Function declarations
void initMemoryMonitor();
void updateMemoryInfo();
MemoryStatus checkMemoryStatus();
void printMemoryInfo();
void printMemoryWarning();
bool isMemoryLow();
void handleMemoryAlert();

// Inline helper functions for quick checks
inline uint32_t getFreeHeap() { return ESP.getFreeHeap(); }
inline uint32_t getTotalHeap() { return ESP.getHeapSize(); }
inline uint8_t getHeapUsagePercent() { 
  return (uint8_t)(((getTotalHeap() - getFreeHeap()) * 100) / getTotalHeap()); 
}