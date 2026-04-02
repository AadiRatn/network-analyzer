// Throughput and latency logic
#include "metrics.h"

static long total_bytes = 0;

void init_metrics() {
    total_bytes = 0;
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
