#include <stdio.h>
#include<stdlib.h>
#include "bar.h"

void main_menu();


int main(){
	main_menu();
	return 0;
}
void main_menu(){
	int n = 0;
//	file_read();
//	FILE *fp = fopen("./user.txt","a+");
	while(1){
		printf("欢迎来到飞驰网咖,请选择您要进行的操作\n");
		printf("1:新用户注册\n"); 
		printf("2:会员注销\n");
		printf("3:查看您的会员信息\n");
		printf("4:查看所有会员信息\n");
		printf("5:修改会员信息\n");
		printf("6:上机\n");
		printf("7:下机\n");
		printf("-------------------------------------------------\n");


		scanf("%d",&n);

		switch(n){
			case 1:
				//int num = sizeof(us)/sizeof(user);
				adduser();
				break;
			case 2:
				deluser();
				break;
			case 3:
				selmsg();
				break;
			case 4:
				seluser();
				break;	
			case 5:
				moduser();
				break;	
			case 6:
				start();
				break;	
			case 7:
				over();
				break;	
			defult:
				printf("您的输入非法，请重试");		
		}
	}
}	
