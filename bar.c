#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bar.h"

#define FILE_PATH "./user.txt"

int count = 0;
user us[100];
int cid = 1000;
char *admin_user = "admin"; 
int administrator = 1000;

//110101200001011234
//110101201001015678



/* 读：把文件中所有 user 结构体读进数组 */
void file_read(void)
{
    FILE *fp = fopen(FILE_PATH, "rb");
    if (!fp) {            /* 文件不存在就读不到，直接返回即可 */
        perror("fopen read");
        return;
    }

    count = 0;            /* 每次启动重新计数 */
    user tmp;
    while (fread(&tmp, sizeof(user), 1, fp) == 1) {
        if (count >= 100) break;   /* 防止数组越界 */
        us[count++] = tmp;
	cid++;
    }
    fclose(fp);
}

/* 写：把当前数组里实际有效的 count 条记录写回文件 */
void file_write(void)
{
    FILE *fp = fopen(FILE_PATH, "wb");
    if (!fp) {
        perror("fopen write");
        return;
    }

    size_t written = fwrite(us, sizeof(user), count, fp);
    if (written != (size_t)count)
        perror("fwrite");

    fclose(fp);
}



//会员注册
void adduser(){
	char username[10];
	int password;
	printf("该操作需要管理员权限，请验证管理员权限\n");
	printf("请输入账号");
	scanf("%s",username);
	printf("请输入密码");
	scanf("%d",&password);
	if(!((strcmp(username,admin_user)==0) && (password == administrator))){
		fprintf(stderr,"权限验证失败\n");
		return;	
	}



	file_read();
	int n = sizeof(us)/sizeof(user);
	char id_card[25];
	printf("请输入您的身份证:\n");
	scanf("%s",id_card);
	if(strlen(id_card)!=18){
		printf("您输入的身份证非法，请验证后输入\n");
		return;
	}

	//判断是否成年
	// 1. 获取当前时间戳
	time_t now = time(NULL);
	// 2. 转换为本地时间结构
	struct tm *local_time = localtime(&now);
	// 3. 计算实际年份（tm_year = 年份 - 1900）
	int current_year = local_time->tm_year + 1900;
	char birth_year[5];

	// 提取年份（第6-9位）
	strncpy(birth_year, &id_card[6], 4);


	int age = current_year - atoi(birth_year);
	if(age < 18){
		printf("该用户未成年，无法上网\n");
		return;
	}
	

	for(int i=0;i<n;i++){
		if(strcmp(us[i].ID_card,id_card) == 0 && us[i].is_del == 1){
		       	printf("该用户已注册过，无需重新注册\n");
			return;
		}
	}

	user u1 = {.cardID=++cid,.money=0,.is_del=1};
	strcpy(u1.ID_card, id_card);

	printf("请输入姓名: ");
	scanf("%19s", u1.name); // 限制最大长度，防止溢出
	getchar(); // 吸收换行符

	char genderInput[5];  // 存储用户输入的"男"或"女"

	printf("请输入性别（男/女）：");
	scanf("%s", genderInput);

	// 比较输入的字符串，转换为short类型
	if (strcmp(genderInput, "男") == 0) {
		u1.sex = 1;  // 男对应1
	} else if (strcmp(genderInput, "女") == 0) {
		u1.sex = 0;  // 女对应0
	} else {
		printf("输入错误！请输入'男'或'女'\n");
		return ;  // 输入无效时退出
	}


	printf("请输入电话号码: ");
	scanf("%19s", u1.tel); // 用字符串存储更灵活
	getchar();

	// 自动获取当前时间作为注册时间
	u1.Reg_time = time(NULL);  // 关键：获取当前系统时间

	printf("请输入您要充值的金额,新会员首次充值超过30元送100元网费：");
	int m;
	scanf("%d",&m);
	if(m >= 30){
		u1.money = m + 100;
	}else{
		u1.money = m;
	}

	us[count++] = u1;	
		
	file_write();	
	
	printf("恭喜您成为飞驰网咖会员!\n");
	printf("-------------------------------------------------\n");

}

void selmsg(){
	file_read();
	int n = sizeof(us)/sizeof(user);
	char id_card[25];
	printf("请输入您的身份证:\n");
	scanf("%s",id_card);
	for(int i=0;i<n;i++){
		if(strcmp(us[i].ID_card,id_card) == 0 && us[i].is_del == 1){
			// 打印cardID
			printf("  卡号：%d\n", us[i].cardID);

			// 打印姓名
			printf("  姓名：%s\n", us[i].name);

			// 打印性别（转换为文字显示）
			printf("  性别：%s\n", us[i].sex == 1 ? "男" : "女");

			// 打印电话号码
			printf("  电话：%s\n", us[i].tel);

			// 打印身份证号
			printf("  身份证号：%s\n", us[i].ID_card);

			//打印余额
			printf("  余额: %d\n",us[i].money);


			// 打印注册时间（转换为可读格式）
			time_t reg_time = us[i].Reg_time;
			struct tm *tm_info = localtime(&reg_time);
			char time_str[64];
			strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
			printf("  注册时间：%s\n", time_str);

			printf("-------------------------------------------------\n");
			return;
		}
	}
	printf("未查到您的会员信息，请先注册！\n");


}

//修改会员信息
void moduser(){
	char username[10];
	int password;
	printf("该操作需要管理员权限，请验证管理员权限\n");
	printf("请输入账号");
	scanf("%s",username);
	printf("请输入密码");
	scanf("%d",&password);
	if(!((strcmp(username,admin_user)==0) && (password == administrator))){
		fprintf(stderr,"权限验证失败\n");
		return;
	}




	file_read();
	int n = sizeof(us)/sizeof(user);
	char id_card[25];
	printf("请输入您的身份证:\n");
	scanf("%s",id_card);

	int m = 0;
	for(int i=0;i<n;i++){
		if(strcmp(us[i].ID_card,id_card) == 0 && us[i].is_del == 1){
			m = 1;
			printf("请选择您要修改用户的数据1:手机号 2:充值");
			int a;
			scanf("%d",&a);
			if(a == 1){
				printf("请输入用户的新手机号:");
				scanf("%s",us[i].tel);
				
			}else if(a == 2){
				printf("请输入用户要充值的金额:");
				int m;
				scanf("%d",&m);
				us[i].money += m;
				
			}
		}
	}
	if(m == 0){
		printf("未查找到会员信息!\n");
		return;
	}

	file_write();
	printf("-------------------------------------------------\n");

}

//注销会员信息
void deluser(){
	char username[10];
        int password;
        printf("该操作需要管理员权限，请验证管理员权限\n");
        printf("请输入账号");
        scanf("%s",username);
        printf("请输入密码");
        scanf("%d",&password);
        if(!((strcmp(username,admin_user)==0) && (password == administrator))){
                fprintf(stderr,"权限验证失败\n");
                return;
        }




	file_read();
	
	char id_card[25];
	printf("请输入会员的身份证:\n");
	scanf("%s",id_card);

	int m = 0;
	for(int i=0;i<count;i++){
		if(strcmp(us[i].ID_card,id_card) == 0 && us[i].is_del == 1){
			us[i].is_del = 0;
			m = 1;
		}
	}
	if(m == 0){
		printf("该会员不存在\n");
	}else{
		printf("会员注销成功\n");
	}
	file_write();
	printf("-------------------------------------------------\n");

}

void seluser(){
	char username[10];
        int password;
        printf("该操作需要管理员权限，请验证管理员权限\n");
        printf("请输入账号");
        scanf("%s",username);
        printf("请输入密码");
        scanf("%d",&password);
        if(!((strcmp(username,admin_user)==0) && (password == administrator))){
                fprintf(stderr,"权限验证失败\n");
                return;
        }



	file_read();

        for(int i=0;i<count;i++){
		if(us[i].is_del == 1)
		printf("卡号为%d的用户信息 姓名:%s  余额:%d 电话:%s\n",us[i].cardID,us[i].name,us[i].money,us[i].tel);		
	}
	printf("-------------------------------------------------\n");
}


//上机
void start(){
	file_read();

        char login[25];
        printf("请输入您的身份证或手机号:\n");
        scanf("%s",login);

        int m = 0;
        for(int i=0;i<count;i++){
                if((strcmp(us[i].ID_card,login) == 0 || strcmp(us[i].tel,login) == 0) && us[i].is_del == 1){
                	if(us[i].money == 0){
				m = 1;
				printf("您的余额不足，请先充值\n");
			}else{
				m =1;
				printf("上机成功\n");
				// 记录上机时间
   				 us[i].start_time = time(NULL);
   				 us[i].over_time = 0;  // 重置下机时间
			}
		}
        }
	if(m == 0){
                printf("未查找到会员信息!\n");
                return;
        }

	file_write();

	printf("-------------------------------------------------\n");

}

//下机
void over(){
	file_read();

        char logout[25];
        printf("请输入您的身份证或手机号:\n");
	scanf("%s",logout);

	int m = 0;
	for(int i=0;i<count;i++){
		if((strcmp(us[i].ID_card,logout) == 0 || strcmp(us[i].tel,logout) == 0) && us[i].is_del == 1 && us[i].start_time != 0 && us[i].over_time == 0){
			m =1;
			printf("下机成功\n");
			// 记录下机时间
			us[i].over_time = time(NULL);
			// 计算上机时长（小时）
			double hours = difftime(us[i].over_time, us[i].start_time) / 3600.0;
			us[i].money -= hours * 10;
			//清零上机时间
			us[i].start_time = 0;
		}
	}
        
        if(m == 0){
                printf("未查找到会员上机信息!\n");
                return;
        }

	file_write();

        printf("-------------------------------------------------\n");

}


