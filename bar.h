#ifndef USER_H
#define USER_H

#include <time.h>



typedef struct {
        int cardID;
        char name[20];
	int age;
        short sex;
        char tel[12];
        time_t Reg_time;    //注册时间
        char ID_card[25];       //身份证 
	int money;            //余额
	int is_del;          //是否删除
	time_t start_time;    //上机时间
	time_t over_time;     //下机时间
} user;

void moduser();

void file_read();

void adduser();

void selmsg();

void deluser();

void seluser();

void start();

void over();

extern int  count;
extern int  cid;
extern user us[100];

#endif
