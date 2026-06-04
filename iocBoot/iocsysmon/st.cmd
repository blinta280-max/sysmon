#!../../bin/linux-x86_64/sysmon
epicsEnvSet("IOC","iocsysmon")
epicsEnvSet("TOP","../..")

cd "${TOP}"
dbLoadDatabase "dbd/sysmon.dbd"
sysmon_registerRecordDeviceDriver pdbbase
dbLoadRecords "db/sysmon.db"
iocInit
