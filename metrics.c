// Throughput and latency logic
#include "metrics.h"

static long total_bytes = 0;

// Latency tracking state
static struct timeval last_packet_time;
static int has_last_packet = 0;
static double total_delay_ms = 0;
static long packet_count = 0;
static double last_delay_ms = 0;

void init_metrics() {
    total_bytes = 0;
    has_last_packet = 0;
    total_delay_ms = 0;
    packet_count = 0;
    last_delay_ms = 0;
}

void update_bytes(int packet_size) {
    total_bytes += packet_size;
}

double compute_throughput(time_t start_time, time_t current_time) {
    double elapsed = difftime(current_time, start_time);

    if (elapsed <= 0)
        return 0;

    return total_bytes / elapsed;
}

long get_total_bytes() {
    return total_bytes;
}

void update_latency(struct timeval *current_time) {
    if (has_last_packet) {
        // Calculate delay between this packet and the previous one
        double sec_diff  = current_time->tv_sec  - last_packet_time.tv_sec;
        double usec_diff = current_time->tv_usec - last_packet_time.tv_usec;
        last_delay_ms = (sec_diff * 1000.0) + (usec_diff / 1000.0);

        total_delay_ms += last_delay_ms;
        packet_count++;
    }

    last_packet_time = *current_time;
    has_last_packet = 1;
}

double get_avg_latency() {
    if (packet_count == 0)
        return 0;
    return total_delay_ms / packet_count;
}

double get_last_latency() {
    return last_delay_ms;
}
