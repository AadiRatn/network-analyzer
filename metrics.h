#ifndef METRICS_H
#define METRICS_H

#include <time.h>

// Initialize counters
void init_metrics();

// Update byte counters
void update_bytes(int packet_size);

// Compute throughput (bytes/sec)
double compute_throughput(time_t start_time, time_t current_time);

// Get total bytes captured
long get_total_bytes();

#endif
