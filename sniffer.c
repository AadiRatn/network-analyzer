// Packet capture + header parsing

#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
//#include <netinet/tcp.h>
#include <time.h>
#include <sys/time.h>

#include "metrics.h"

int main(void)
{
    int sock; 
    unsigned char buffer[65536];
    struct sockaddr saddr;
    socklen_t saddr_size = sizeof(saddr);
    
    time_t start_time;

    sock = socket(AF_INET, SOCK_RAW,IPPROTO_TCP);
    if (sock < 0){
        perror("Socket error");
        return 1;
    }

    FILE *log = fopen("packet_log.csv","w");
    fprintf(log,"timestamp,src_ip,dst_ip,packet_size,delay_ms\n");

    printf("Packet capture started...\n");
    
    init_metrics();
    start_time = time(NULL);

    printf("Sniffer started...\n");

    while(1) {
        int size = recvfrom(sock,buffer,sizeof(buffer),0,&saddr,&saddr_size);
        
        if (size < 0) {
            perror("Packet receive failed");
            break;
        }


        struct iphdr *ip = (struct iphdr *)buffer;

        struct in_addr src,dst;
        src.s_addr = ip->saddr;
        dst.s_addr = ip->daddr;
        
        time_t now = time(NULL);

        // Latency: high-resolution timestamp for inter-packet delay
        struct timeval tv_now;
        gettimeofday(&tv_now, NULL);
        update_latency(&tv_now);

        update_bytes(size);

        double throughput = compute_throughput(start_time,now);
        double delay = get_last_latency();

        printf("SRC: %s | DST: %s | SIZE: %d | THROUGHPUT: %.2f B/s | DELAY: %.3f ms\n",
               inet_ntoa(src),
               inet_ntoa(dst),
               size,
               throughput,
               delay);

        fprintf(log, "%ld,%s,%s,%d,%.3f\n",now,inet_ntoa(src),inet_ntoa(dst),size,delay);

        fflush(log);
    }
    fclose(log);
    close(sock);
    return 0;
}

