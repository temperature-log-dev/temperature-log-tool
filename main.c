/* main.c */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "temperature.h"
#include "log.h"

typedef char String[1024];

int main(void){
    double temp, ave;
    String inputStr;
    bool endFlg = true;
    Statistics tempStatus = {0};
    FILE *fp;

    char filename[] = "data.csv";

    if((fp = fopen(filename, "a")) == NULL){
        exit(1);
    }

    //入力受付
    while(endFlg){
        printf("温度を入力してください（qで終了）：");
        scanf("%1023s", inputStr);

        //入力された文字が想定通りかチェック→q以外は数値として扱う
        //入力がqであればendFlgをfalseでループを抜ける
        if(inputStr[0] == 'q'){
            endFlg = false;
        } else {
            temp = atof(inputStr);
            Status status = tempJudge(temp);
            const char* statusStr = statusToString(status);

            printf("%f°C → %s\n", temp, statusStr);

            statisticsUpd(temp, &tempStatus);
            writeCsvLog(fp, tempStatus.count, temp, statusStr);
        }
    }
    fclose(fp);

    putchar('\n');
    printf("入力を終了しました\n");
    //統計情報の表示
    if(tempStatus.count != 0){
        ave = calcAve(tempStatus.sum, tempStatus.count);
        printf("回数　：%d\n最大値：%f\n最小値：%f\n平均値：%f\n", tempStatus.count, tempStatus.max, tempStatus.min, ave);
    } else {
        printf("入力データはありません\n");
    }

    return 0;
}
