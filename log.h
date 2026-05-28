/* log.h */
#include <stdio.h>
#ifndef LOG_H
#define LOG_H

//ログ関連関数のプロトタイプ宣言
void writeCsvLog(FILE* fp, int count, double temp, const char* strStatus);

#endif
