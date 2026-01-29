#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Function to read CPU usage
float getCPUUsage() {
    FILE *fp;
    long total1, idle1, total2, idle2;

    fp = fopen("/proc/stat", "r");
    fscanf(fp, "cpu %ld %*ld %*ld %ld", &total1, &idle1);
    fclose(fp);

    sleep(1);

    fp = fopen("/proc/stat", "r");
    fscanf(fp, "cpu %ld %*ld %*ld %ld", &total2, &idle2);
    fclose(fp);

    return 100.0 * (1.0 - (float)(idle2 - idle1) / (float)(total2 - total1));
}

// Function to read Memory usage
float getMemoryUsage() {
    FILE *fp;
    long total, available;

    fp = fopen("/proc/meminfo", "r");
    fscanf(fp, "MemTotal: %ld kB\nMemAvailable: %ld kB", &total, &available);
    fclose(fp);

    return 100.0 * (1.0 - (float)available / total);
}

int main() {
    FILE *logFile;
    float cpu, memory;

    printf("System Resource Monitor Started...\n");
    printf("Press CTRL+C to stop\n\n");

    while (1) {
        cpu = getCPUUsage();
        memory = getMemoryUsage();

        printf("CPU Usage: %.2f%% | Memory Usage: %.2f%%\n", cpu, memory);

        logFile = fopen("logs/usage.log", "a");
        fprintf(logFile, "CPU: %.2f%% | Memory: %.2f%%\n", cpu, memory);
        fclose(logFile);

        sleep(2);
    }

    return 0;
}
