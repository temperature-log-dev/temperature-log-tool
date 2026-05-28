/* log.c */
#include <stdio.h>
#include <stdlib.h>
#include "temperature.h"
#include "log.h"

//ログ出力関数
void writeCsvLog(FILE* fp, int id, double temp, const char* strStatus){
    int cn = fprintf(fp, "%d,%f,%s\n", id, temp, strStatus);

    if(cn < 0){
        printf("書き込みに失敗しました\n");
        fclose(fp);
        exit(1);
    }
}
