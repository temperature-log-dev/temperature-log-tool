/* temperature.c */
#include <stdio.h>
#include "temperature.h"

//温度判定関数
Status tempJudge(double temp){
    if(temp < 25.0){
        return NORMAL;
    }

    if(temp < 30.0){
        return WARNING;
    }
    
    return ERROR;
}

//判定結果の文字列変換
const char* statusToString(Status status){    //戻り値は読み取り専用なのでconstをつける
    const char* statusStr;    //statusStrは先頭アドレスを格納するポインタ変数
    switch(status){
        case NORMAL:
            statusStr = "NORMAL";   //statusStrがNORMALの先頭アドレスを指すようにする
            break;                  //statusStr が "NORMAL" の先頭文字 'N' の場所を指すようになる
        case WARNING:
            statusStr = "WARNING";
            break;
        case ERROR:
            statusStr = "ERROR";
            break;
        default:
            statusStr = "UNKNOWN";
            break;
    }
    return statusStr;
}

//統計情報の更新
void statisticsUpd(double temp, Statistics* tempStatusAdr){
    (*tempStatusAdr).count++; //countインクリメント

    if((*tempStatusAdr).count == 1){  //1回目に限り比較値として現在温度を入れる
        (*tempStatusAdr).max = temp;
        (*tempStatusAdr).min = temp;
    }

    if((*tempStatusAdr).max < temp){
        (*tempStatusAdr).max = temp;
    }
    if((*tempStatusAdr).min > temp){
        (*tempStatusAdr).min = temp;
    }

    (*tempStatusAdr).sum += temp;

    return;
}

//平均値の計算
double calcAve(double sum, int count){
    double ave = 0;
    ave = (double)sum / count;
    return ave;
}
