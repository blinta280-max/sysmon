#include <aSubRecord.h>
#include <registryFunction.h>
#include <epicsExport.h>
#include <errlog.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>

static long sysmonInit(aSubRecord *prec) {
    return 0;
}

static long sysmonProcess(aSubRecord *prec) {

    /* load average */
    double load1 = 0.0, load5 = 0.0, load15 = 0.0;
    FILE *l = fopen("/proc/loadavg", "r");
    if (!l) {
        epicsPrintf("sysmon: cannot open /proc/loadavg\n");
    } else {
        if (fscanf(l, "%lf %lf %lf", &load1, &load5, &load15) != 3)
            epicsPrintf("sysmon: read failed /proc/loadavg\n");
        fclose(l);
    }
    *(double *)prec->vala = load1;
    *(double *)prec->valb = load5;
    *(double *)prec->valc = load15;

    /* cpu count */
    long ncpu = sysconf(_SC_NPROCESSORS_ONLN);
    if (ncpu < 0) {
        epicsPrintf("sysmon: sysconf failed\n");
        ncpu = 0;
    }
    *(epicsInt32 *)prec->vald = (epicsInt32)ncpu;

    /* ram in GiB */
    uint64_t memtotal = 0;
    FILE *f = fopen("/proc/meminfo", "r");
    if (!f) {
        epicsPrintf("sysmon: cannot open /proc/meminfo\n");
    } else {
        if (fscanf(f, "MemTotal: %lu kB", &memtotal) != 1)
            epicsPrintf("sysmon: read failed /proc/meminfo\n");
        fclose(f);
    }
    *(double *)prec->vale = (double)memtotal / (1024.0 * 1024.0);

    /* uptime in seconds */
    double uptime = 0.0;
    FILE *u = fopen("/proc/uptime", "r");
    if (!u) {
        epicsPrintf("sysmon: cannot open /proc/uptime\n");
    } else {
        if (fscanf(u, "%lf", &uptime) != 1)
            epicsPrintf("sysmon: read failed /proc/uptime\n");
        fclose(u);
    }
    *(double *)prec->valf = uptime;

    return 0;
}

epicsRegisterFunction(sysmonInit);
epicsRegisterFunction(sysmonProcess);
