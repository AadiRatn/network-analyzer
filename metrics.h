#ifndef METRICS_H
#define METRICS_H

#include <time.h>
#include <sys/time.h>

// Initialize counters
void init_metrics();

// Update byte counters
void update_bytes(int packet_size);

// Compute throughput (bytes/sec)
double compute_throughput(time_t start_time, time_t current_time);

// Get total bytes captured
long get_total_bytes();

// Update inter-packet latency (call after each packet)
void update_latency(struct timeval *current_time);

// Get average inter-packet delay in milliseconds
double get_avg_latency();

// Get the latest inter-packet delay in milliseconds
double get_last_latency();

#endif
