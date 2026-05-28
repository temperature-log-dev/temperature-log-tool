/* temperature.h */
#ifndef TEMPERATURE_H
#define TEMPERATURE_H

typedef enum {NORMAL = 0, WARNING = 1, ERROR = 2} Status;

typedef struct{
    int count;
    double sum;
    double max;
    double min;
} Statistics;

//温度関連関数
Status tempJudge(double temp);
const char* statusToString(Status status);
void statisticsUpd(double temp, Statistics* tempStatusAdr);
double calcAve(double sum, int count);

#endif
