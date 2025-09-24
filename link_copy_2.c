#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<stdbool.h>

typedef struct Card{
    char cardID[20];       
    char password[20];     
    double money;           
    int status;            // 卡状态，0表示下线，1表示在线，2表示销户
    time_t openTime;       
    struct log* log_head;        
    struct log* log_tail;    
    struct Trade* trade_head;    
    struct Trade* trade_tail;    
    struct Card* next;      
}Card;

typedef struct log{
    char cardID[20];
    time_t login_time;
    time_t logout_time;
    struct log* next;
}log;

typedef struct Trade{
    char cardID[20];
    double trade_money;
    int status;             // 交易状态，0表示充值，1表示退费
    time_t time;
    struct Trade* next; 
}Trade;

typedef struct Cards{
    Card* head;
    Card* tail;
    int count;
}Cards;

typedef struct Logs{
    log* head;
    log* tail;
    int count;
}Logs;

typedef struct Trades{
    Trade* head;
    Trade* tail;
    int count;
}Trades;

typedef struct {
    bool valid;
    int year;
    int month;
    int day;
    char str_date[20];
} DateValidationResult;

bool AddCard(char* cardID, char* password, double money, Cards* Cards, Trades* Trades);
Card* FindCard(char* cardID, Cards* Cards);
bool DeleteCard(char* cardID, char* password, Cards* Cards,Trades* Trades);
void Login_Card(char* cardID, char* password,Cards* Cards, Logs* Logs, Trades* Trades);
time_t trans_time(char* date_str);
bool is_valid_date(char* date_str);
DateValidationResult get_input_time(const char *prompt, bool is_start_time);
bool AddTrade(Card* findcard, double money, int status, Trades* Trades);
int FindTrade(Card* findcard, char* start_time, char* end_time);
int FindLog(Card* findcard, char* start_time, char* end_time);
void GetCard(Cards* Cards, Logs* Logs, Trades* Trades);
void SaveData(Cards* cards, Logs* logs, Trades* trades);
void LoadData(Cards* cards, Logs* logs, Trades* trades);
void ClearData(Cards* cards, Logs* logs, Trades* trades);

int main(){
    int choice;
    char cardID[20];
    char password[20];
    char confirm_password[20];
    double money;
    Cards Cards={NULL,NULL,0};
    Logs Logs={NULL,NULL,0};
    Trades Trades={NULL,NULL,0};
    printf("是否加载数据？(1=是, 0=否): ");
    scanf("%d", &choice);
    if (choice == 1) {
    LoadData(&Cards,&Logs,&Trades);
    }
    else if (choice == 0) {
        printf("确认不加载数据\n");
    }
    else {
        printf("输入错误，请重新输入！\n");
        return 0;
    }
    while(1){
        printf("欢迎使用银行管理系统！\n");
        printf("1.添加\n");
        printf("2.查询\n");
        printf("3.注销\n");
        printf("4.上机\n");
        printf("5.统计\n");
        printf("6.保存数据\n");
        printf("7.清除数据\n");
        printf("0.退出\n");
        printf("请输入您的选择：");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                //添加
                printf("请输入卡号：");
                scanf("%s",cardID);
                if (strlen(cardID)>=20)
                    printf("卡号长度不能超过20！\n");
                else if (FindCard(cardID,&Cards)) {
                    printf("该卡号已存在，请重新输入！\n");
                    break;
                }
                printf("请输入密码：");
                scanf("%s",password);
                printf("请确认密码：");
                scanf("%s",confirm_password);
                if(strcmp(password,confirm_password)!=0){
                    printf("两次输入的密码不一致，请重新输入！\n");
                    break;
                }
                printf("请输入充值金额：");
                scanf("%lf",&money);
                if (money<=0) {
                    printf("充值金额必须大于0！");
                    break;
                }
                if (AddCard(cardID,password,money,&Cards,&Trades))
                    printf("开卡成功！\n");
                printf("\n");
                break;
            case 2:
                //查询
                printf("请输入卡号：");
                scanf("%s",cardID);
                printf("请选择查询方式：\n");
                printf("1.精确查找\n");
                printf("2.模糊查找\n");
                printf("请输入您的选择：");
                scanf("%d",&choice);
                getchar();
                if (choice == 1) {
                    Card* findcard1 = FindCard(cardID,&Cards);
                    int flag1 = 0;
                    if (findcard1) {
                        printf("卡号：%s\n",findcard1->cardID);
                        printf("余额：%.2f\n",findcard1->money);
                        if (findcard1->status == 0)
                            printf("状态：下线\n");
                        else if (findcard1->status == 1)
                            printf("状态：在线\n");
                        else if (findcard1->status == 2)
                            printf("状态：销户\n");
                        flag1 = 1;
                    }
                    if (flag1 == 0) {
                        printf("该卡号不存在！\n");
                    }
                } else if (choice == 2) {
                    Card* findcard2 = Cards.head;
                    int flag2 = 0;
                    while(findcard2!=NULL){
                        if(strstr(findcard2->cardID,cardID)!=NULL){
                            printf("-------------\n");
                            printf("卡号：%s\n",findcard2->cardID);
                            printf("余额：%.2f\n",findcard2->money);
                            if (findcard2->status == 0)
                                printf("状态：下线\n");
                            else if (findcard2->status == 1)
                                printf("状态：在线\n");
                            else if (findcard2->status == 2)
                                printf("状态：销户\n");
                            flag2 = 1;
                        }
                        findcard2=findcard2->next;
                    }
                    if (findcard2 == NULL && flag2 == 0) {
                        printf("没有找到符合条件的卡！\n");
                    }
                }
                else {
                    printf("输入错误，请重新输入！\n");
                }
                printf("\n");
                break;
            case 3:
                //注销
                printf("请输入卡号：");
                scanf("%s",cardID);
                printf("请输入密码：");
                scanf("%s",password);
                if (DeleteCard(cardID,password,&Cards,&Trades))
                    printf("销户成功！\n");
                printf("\n");
                break;
            case 4:
                //上机
                printf("请输入卡号：");
                scanf("%s",cardID);
                printf("请输入密码：");
                scanf("%s",password);
                Login_Card(cardID,password,&Cards,&Logs,&Trades);
                printf("\n");
                break;
            case 5:
                //统计
                GetCard(&Cards,&Logs,&Trades);
                printf("\n");
                break;
            case 6:
                //保存数据
                SaveData(&Cards, &Logs, &Trades);
                printf("\n");
                break;
            case 7:
                //清除数据
                ClearData(&Cards, &Logs, &Trades);
                printf("\n");
                break;
            case 0:
                //退出
                printf("是否保存数据？(1=是, 0=否): ");
                scanf("%d", &choice);
                if (choice == 1) {
                    SaveData(&Cards, &Logs, &Trades);
                }
                printf("欢迎下次使用！\n");
                return 0;
            default:
                printf("输入错误，请重新输入！\n");
                break;
        }
    }
    return 0;
}

Card* FindCard(char* cardID, Cards* Cards){
    Card* findcard = Cards->head;
    while(findcard!=NULL){
        if(strcmp(findcard->cardID,cardID)==0)
            return findcard;
        findcard=findcard->next;
    }
    return NULL;
}

bool AddCard(char* cardID, char* password, double money, Cards* Cards, Trades* Trades){
    Card* newCard = malloc(sizeof(Card));
    if (!newCard) return false;
    strcpy(newCard->cardID,cardID);
    strcpy(newCard->password,password);
    newCard->money = 0;
    newCard->status = 0;
    newCard->openTime = time(NULL);
    newCard->log_head = NULL;
    newCard->log_tail = NULL;
    newCard->trade_head = NULL;
    newCard->trade_tail = NULL;
    if (AddTrade(newCard, money, 0, Trades))
        printf("充值成功！\n");
    newCard->next = NULL;
    if (!Cards->head) {
        Cards->head = newCard;
        Cards->tail = newCard;
    } else {
        Cards->tail->next = newCard;
        Cards->tail = newCard;
    }
    Cards->count++;
    return true;
}

bool DeleteCard(char* cardID, char* password, Cards* Cards,Trades* Trades){
    Card* findcard = FindCard(cardID,Cards);
    if (findcard) {
        if (strcmp(findcard->password,password)==0) {
            findcard->status = 2;
            if (AddTrade(findcard, findcard->money, 1,Trades))
                printf("退费成功！\n");
            return true;
        } else {
            printf("密码错误！\n");
            return false;
        }
    } else {
        printf("该卡不存在！\n");
        return false;
    }
}

void Login_Card(char* cardID, char* password,Cards* Cards, Logs* Logs, Trades* Trades){
    Card* findcard = FindCard(cardID,Cards);
    if (findcard) {
        if (findcard->status == 0) {
            if (strcmp(findcard->password,password)==0) {
                findcard->status = 1;
                log* newlog = malloc(sizeof(log));
                strcpy(newlog->cardID, findcard->cardID);
                newlog->login_time = time(NULL);
                newlog->logout_time = 0;
                newlog->next = NULL;
                if (findcard->log_head == NULL) {
                    findcard->log_head = newlog;
                    findcard->log_tail = newlog;
                } else {
                    findcard->log_tail->next = newlog;
                    findcard->log_tail = newlog;
                }
                if (Logs->head == NULL) {
                    Logs->head = findcard->log_tail;
                    Logs->tail = findcard->log_tail;
                } else {
                    Logs->tail->next = findcard->log_tail;
                    Logs->tail = findcard->log_tail;
                }
                Logs->count++;
                int choice;
                double money;
                while(1){
                    printf("欢迎卡号：%s 的用户！\n",findcard->cardID);
                    printf("您的余额为：%.2f\n",findcard->money);
                    printf("请选择你所需要办理的业务：\n");
                    printf("1.充值\n");
                    printf("2.退费\n");
                    printf("3.查询交易记录\n");
                    printf("4.查询日志\n");
                    printf("5.修改密码\n");
                    printf("0.下机\n");
                    printf("请输入您的选择：");
                    scanf("%d",&choice);
                    getchar();
                    switch(choice){
                        case 1:
                            //充值
                            printf("请输入充值金额：");
                            scanf("%lf",&money);
                            if(AddTrade(findcard,money,0,Trades))
                                printf("充值成功！\n");
                            printf("\n");
                            break;
                        case 2:
                            //退款
                            printf("请输入退款金额：");
                            scanf("%lf",&money);
                            if (money > findcard->money) {
                                printf("退款金额大于余额！\n");
                                break;
                            }
                            if(AddTrade(findcard,money,1,Trades))
                                printf("退款成功！\n");
                            printf("\n");
                            break;
                        case 3:
                            //查询交易记录
                            printf("=== 开始时间 ===\n");
                            DateValidationResult start_time1 = get_input_time("请输入开始时间（格式 yyyy-mm-dd，回车使用默认值 1970-01-01）：", true);
                            printf("\n=== 结束时间 ===\n");
                            DateValidationResult end_time1 = get_input_time("请输入结束时间（格式 yyyy-mm-dd，回车使用默认值 当前日期）：", false);
                            printf("\n=== 输入结果 ===\n");
                            printf("开始时间：%s\n", start_time1.str_date);
                            printf("结束时间：%s\n", end_time1.str_date);
                            int flag_trade=FindTrade(findcard,start_time1.str_date,end_time1.str_date);
                            if (flag_trade==0){
                                printf("该卡暂无交易记录！\n");
                            }
                            else if (flag_trade==1){
                                printf("交易记录如上：\n");
                            }
                            else if (flag_trade==2){
                                printf("没有找到符合条件的交易记录！\n");
                            }
                            printf("\n");
                            break;
                        case 4:
                            //查询日志
                            printf("=== 开始时间 ===\n");
                            DateValidationResult start_time2 = get_input_time("请输入开始时间（格式 yyyy-mm-dd，回车使用默认值 1970-01-01）：", true);
                            printf("\n=== 结束时间 ===\n");
                            DateValidationResult end_time2 = get_input_time("请输入结束时间（格式 yyyy-mm-dd，回车使用默认值 当前日期）：", false);
                            printf("\n=== 输入结果 ===\n");
                            printf("开始时间：%s\n", start_time2.str_date);
                            printf("结束时间：%s\n", end_time2.str_date);
                            int flag_log=FindLog(findcard,start_time2.str_date,end_time2.str_date);
                            if (flag_log==0){
                                printf("该卡暂无日志记录！\n");
                            }
                            else if (flag_log==1){
                                printf("日志记录如上：\n");
                            }
                            else if (flag_log==2){
                                printf("没有找到符合条件的日志记录！\n");
                            }
                            printf("\n");
                            break;
                        case 5:
                            //修改密码
                            printf("请输入新密码：");
                            char new_password[20];
                            scanf("%s",new_password);
                            printf("请确认新密码：");
                            char confirm_password[20];
                            scanf("%s",confirm_password);
                            if(strcmp(new_password,confirm_password)!=0){
                                printf("两次输入的密码不一致，请重新输入！\n");
                                break;
                            }
                            strcpy(findcard->password, new_password);
                            printf("密码修改成功！\n");
                            printf("\n");
                            break;
                        case 0:
                            //下机
                            findcard->status = 0;
                            findcard->log_tail->logout_time = time(NULL);
                            printf("下机成功！\n");
                            printf("欢迎下次使用！\n");
                            printf("\n");
                            return;
                        default:
                            printf("输入错误，请重新输入！\n");
                            printf("\n");
                            break;
                    }
                }
            } else {
                printf("密码错误！\n");
            }
        }
        else if(findcard->status == 1) {
            printf("该卡已上机！\n");
        }
        else if(findcard->status == 2) {
            printf("该卡已注销或失效！\n");
        }
    }
    else{
        printf("该卡不存在！\n");
    }
    return;
}

time_t trans_time(char* date_str) {
    struct tm tm_date = {0};
    if (sscanf(date_str, "%d-%d-%d", &tm_date.tm_year, &tm_date.tm_mon, &tm_date.tm_mday) != 3) {
        return (time_t)-1; 
    }
    tm_date.tm_year -= 1900;
    tm_date.tm_mon -= 1;
    tm_date.tm_hour = 0;
    tm_date.tm_min = 0;
    tm_date.tm_sec = 0;

    return mktime(&tm_date);
}

bool is_valid_date(char* date) {
    if (strlen(date) != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(date[i])) return false;
    }
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3)
        return false;
    if (year < 1970 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        bool is_leap = (year % 400 == 0) || (year % 100 != 0 && year % 4 == 0);
        if (day > (is_leap ? 29 : 28)) return false;
    } else if (day > days_in_month[month-1]) {
        return false;
    }
    return true;
}

DateValidationResult get_input_time(const char *prompt, bool is_start_time) {
    char input[20];
    DateValidationResult result = {false, 0, 0, 0, ""};
    while (1) {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
        if (input[strlen(input)-1] != '\n') {
            while (getchar() != '\n'); 
            printf("错误：输入过长，请重新输入！\n");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            if (is_start_time) {
                strcpy(result.str_date, "1970-01-01");
                result.year = 1970;
                result.month = 1;
                result.day = 1;
            } else {
                time_t now = time(NULL);
                struct tm *tm_now = localtime(&now);
                snprintf(result.str_date, sizeof(result.str_date), "%04d-%02d-%02d",
                        tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday);
                result.year = tm_now->tm_year + 1900;
                result.month = tm_now->tm_mon + 1;
                result.day = tm_now->tm_mday;
            }
            result.valid = true;
            return result;
        }
        
        if (is_valid_date(input)) {
            sscanf(input, "%d-%d-%d", &result.year, &result.month, &result.day);
            strcpy(result.str_date, input);
            result.valid = true;
            return result;
        }
        
        printf("错误：请输入有效的 yyyy-mm-dd 格式日期！\n");
    }
}

bool AddTrade(Card* findcard, double money, int status, Trades* Trades){
    Trade* newTrade = malloc(sizeof(Trade));
    if (!newTrade) return false;
    if (money <0){
        printf("交易金额不能为负！\n");
        return false;
    } 
    else if (money == 0){
        printf("交易金额不能为0！\n");
        return false;
    }
    strcpy(newTrade->cardID,findcard->cardID);
    newTrade->trade_money = money;
    newTrade->status = status;       //0表示充值，1表示退费
    newTrade->time = time(NULL);
    newTrade->next = NULL;
    if (!findcard->trade_head) {
        findcard->trade_head = newTrade;
        findcard->trade_tail = newTrade;
    } else {
        findcard->trade_tail->next = newTrade;
        findcard->trade_tail = newTrade;
    };
    if (status == 0) {
        findcard->money += money;
    } else {
        findcard->money -= money;
    };
    if (Trades->head == NULL) {
        Trades->head = newTrade;
        Trades->tail = newTrade;
    } else {
        Trades->tail->next = newTrade;
        Trades->tail = newTrade;
    };
    Trades->count++;
    return true;
}

int FindTrade(Card* findcard, char* start_time, char* end_time){
    if (findcard->trade_head == NULL) {
        return 0;
    }
    int flag=2;
    time_t start_time_t = 0, end_time_t = 0;
    if (strlen(start_time) == 0) {
        start_time_t = 0;
    } else {
        start_time_t = trans_time(start_time);
    }
    if (strlen(end_time) == 0) {
        end_time_t = time(NULL);
    } else {
        end_time_t = trans_time(end_time);
    }
    Trade* findtrade = findcard->trade_head;
    while(findtrade!=NULL){
        if(findtrade->time>=start_time_t && findtrade->time<=(end_time_t + (24 * 60 * 60))){
            flag=1;
            char *time_str = ctime(&findtrade->time);
            time_str[strcspn(time_str, "\n")] = '\0';
            printf("交易时间：%s\n", time_str);   
            if (findtrade->status == 0) {
                printf("交易类型：充值\n");
                printf("交易金额：%.2f\n",findtrade->trade_money);
            } else {
                printf("交易类型：退费\n");
                printf("交易金额：%.2f\n",findtrade->trade_money);
            }
        }
        findtrade=findtrade->next;
    }
    return flag;
}

int FindLog(Card* findcard, char* start_time, char* end_time){
    int flag = 0;
    if (findcard->log_head == NULL) {
        return flag;
    }
    time_t start_time_t = 0, end_time_t = 0;
    if (strlen(start_time) == 0) {
        start_time_t = 0;
    } else {
        start_time_t = trans_time(start_time);
    }
    if (strlen(end_time) == 0) {
        end_time_t = time(NULL);
    } else {
        end_time_t = trans_time(end_time);
    }
    log* findlog = findcard->log_head;
    while(findlog!=NULL){
        if(findlog->login_time>=start_time_t && findlog->login_time<=(end_time_t + (24 * 60 * 60))){
            char *time_str = ctime(&findlog->login_time);
            time_str[strcspn(time_str, "\n")] = '\0';
            printf("登录时间：%s\n", time_str);
            if (findlog->logout_time == 0) {
                printf("登出时间：尚未下机\n");
            } else {
            printf("登出时间：%s",ctime(&findlog->logout_time));
            }
            printf("\n");
            flag=1;
        }
        findlog=findlog->next;
    }
    if (findlog == NULL && flag==0) {
        flag=2;
    }
    return flag;
}

void GetCard(Cards* Cards, Logs* Logs, Trades* Trades){
    int choice;
    time_t start_time_t, end_time_t;
    getchar();
    printf("=== 开始时间 ===\n");
    DateValidationResult start_time = get_input_time("请输入开始时间（格式 yyyy-mm-dd，回车使用默认值 1970-01-01）：", true);
    printf("\n=== 结束时间 ===\n");
    DateValidationResult end_time = get_input_time("请输入结束时间（格式 yyyy-mm-dd，回车使用默认值 当前日期）：", false);
    printf("\n=== 输入结果 ===\n");
    printf("开始时间：%s\n", start_time.str_date);
    printf("结束时间：%s\n", end_time.str_date);
    start_time_t = trans_time(start_time.str_date);
    end_time_t = trans_time(end_time.str_date);
    if (end_time_t < start_time_t) {
        printf("结束时间不能小于开始时间！");
        return;
    }

    struct tm *tm_start = localtime(&start_time_t);
    char title[50];
    strftime(title, sizeof(title), "%Y年%m月开卡情况统计表", tm_start);
    
    while(1){
        printf("请选择统计类型：\n");
        printf("1.开卡情况统计\n");
        printf("2.交易情况统计\n");
        printf("3.日志情况统计\n");
        printf("0.返回上一级\n");
        printf("请输入您的选择：");
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1: {
                // 开卡情况统计
                printf("\n%s\n", title);
                printf("--------------------------------\n");
                printf("卡号\t开卡时间\t\t首次充值金额\n");
                printf("--------------------------------\n");
                
                Card* findcard = Cards->head;
                int count1 = 0;
                double total = 0;
                
                while(findcard != NULL){
                    if(findcard->openTime >= start_time_t && findcard->openTime <= (end_time_t + (24 * 60 * 60))){
                        // 格式化开卡时间
                        char openTimeStr[20];
                        struct tm *tm_open = localtime(&findcard->openTime);
                        strftime(openTimeStr, sizeof(openTimeStr), "%Y-%m-%d %H:%M:%S", tm_open);
                        
                        printf("%s\t%s\t%.2f\n", 
                               findcard->cardID, 
                               openTimeStr, 
                               findcard->trade_head->trade_money);
                        
                        count1++;
                        total += findcard->trade_head->trade_money;
                    }
                    findcard = findcard->next;
                }
                
                printf("--------------------------------\n");
                printf("合计\n");
                printf("开卡数：%d\n", count1);
                printf("金额：%.2f\n", total);
                printf("--------------------------------\n");
                break;
            }
            case 2: {
                // 交易情况统计
                printf("\n%s\n", "交易情况统计表");
                printf("--------------------------------------------\n");
                printf("卡号\t交易时间\t\t类型\t金额\n");
                printf("--------------------------------------------\n");
                
                Trade* findtrade = Trades->head;
                int count2 = 0;
                double total_add = 0, total_refund = 0;
                
                while(findtrade != NULL){
                    if(findtrade->time >= start_time_t && findtrade->time <= (end_time_t + (24 * 60 * 60))){
                        // 格式化交易时间
                        char tradeTimeStr[20];
                        struct tm *tm_trade = localtime(&findtrade->time);
                        strftime(tradeTimeStr, sizeof(tradeTimeStr), "%Y-%m-%d %H:%M:%S", tm_trade);
                        
                        printf("%s\t%s\t%s\t%.2f\n", 
                               findtrade->cardID, 
                               tradeTimeStr,
                               findtrade->status == 0 ? "充值" : "退费",
                               findtrade->trade_money);
                        
                        count2++;
                        if(findtrade->status == 0) {
                            total_add += findtrade->trade_money;
                        } else {
                            total_refund += findtrade->trade_money;
                        }
                    }
                    findtrade = findtrade->next;
                }
                
                printf("--------------------------------------------\n");
                printf("合计\n");
                printf("交易总数：%d\n", count2);
                printf("充值总额：%.2f\n", total_add);
                printf("退费总额：%.2f\n", total_refund);
                printf("净额：%.2f\n", total_add - total_refund);
                printf("--------------------------------------------\n");
                break;
            }
            case 3: {
                // 日志情况统计
                printf("\n%s\n", "登录日志统计表");
                printf("------------------------------------------------\n");
                printf("卡号\t登录时间\t\t\t登出时间\n");
                printf("------------------------------------------------\n");
                
                log* findlog = Logs->head;
                int count3 = 0;
                
                while(findlog != NULL){
                    if(findlog->login_time >= start_time_t && findlog->login_time <= (end_time_t + (24 * 60 * 60))){
                        // 格式化登录时间
                        char loginTimeStr[20], logoutTimeStr[20];
                        struct tm *tm_login = localtime(&findlog->login_time);
                        strftime(loginTimeStr, sizeof(loginTimeStr), "%Y-%m-%d %H:%M:%S", tm_login);
                        
                        if(findlog->logout_time == 0) {
                            strcpy(logoutTimeStr, "尚未登出");
                        } else {
                            struct tm *tm_logout = localtime(&findlog->logout_time);
                            strftime(logoutTimeStr, sizeof(logoutTimeStr), "%Y-%m-%d %H:%M:%S", tm_logout);
                        }
                        
                        printf("%s\t%s\t%s\n", 
                               findlog->cardID, 
                               loginTimeStr,
                               logoutTimeStr);
                        
                        count3++;
                    }
                    findlog = findlog->next;
                }
                
                printf("------------------------------------------------\n");
                printf("合计\n");
                printf("登录记录总数：%d\n", count3);
                printf("------------------------------------------------\n");
                break;
            }
            case 0:
                //退出
                printf("欢迎下次使用！\n");
                return;
            default:
                printf("输入错误，请重新输入！\n");
                break;
        }
    }
}


// 保存数据到文件
void SaveData(Cards* cards, Logs* logs, Trades* trades) {
    FILE* file = fopen("card_system.dat", "wb");
    if (!file) {
        printf("无法打开文件进行保存!\n");
        return;
    }

    // 保存卡片数据
    Card* card = cards->head;
    while (card) {
        // 保存卡片基本信息
        fwrite(card, sizeof(Card), 1, file);
        
        // 保存该卡的日志
        log* l = card->log_head;
        while (l) {
            fwrite(l, sizeof(log), 1, file);
            l = l->next;
        }
        
        // 保存该卡的交易
        Trade* t = card->trade_head;
        while (t) {
            fwrite(t, sizeof(Trade), 1, file);
            t = t->next;
        }
        
        card = card->next;
    }

    fclose(file);
    printf("数据保存成功!\n");
}

// 从文件加载数据
void LoadData(Cards* cards, Logs* logs, Trades* trades) {
    FILE* file = fopen("card_system.dat", "rb");
    if (!file) {
        printf("没有找到保存的数据文件!\n");
        return;
    }

    // 清空现有数据
    cards->head = cards->tail = NULL;
    cards->count = 0;
    logs->head = logs->tail = NULL;
    logs->count = 0;
    trades->head = trades->tail = NULL;
    trades->count = 0;

    // 读取数据
    Card tempCard;
    while (fread(&tempCard, sizeof(Card), 1, file) == 1) {
        // 创建新卡
        Card* newCard = malloc(sizeof(Card));
        *newCard = tempCard;
        newCard->next = NULL;
        newCard->log_head = newCard->log_tail = NULL;
        newCard->trade_head = newCard->trade_tail = NULL;

        // 添加到卡片列表
        if (!cards->head) {
            cards->head = cards->tail = newCard;
        } else {
            cards->tail->next = newCard;
            cards->tail = newCard;
        }
        cards->count++;

        // 读取该卡的日志
        log tempLog;
        while (fread(&tempLog, sizeof(log), 1, file) == 1 && 
               strcmp(tempLog.cardID, newCard->cardID) == 0) {
            log* newLog = malloc(sizeof(log));
            *newLog = tempLog;
            newLog->next = NULL;

            if (!newCard->log_head) {
                newCard->log_head = newCard->log_tail = newLog;
            } else {
                newCard->log_tail->next = newLog;
                newCard->log_tail = newLog;
            }

            // 添加到全局日志列表
            if (!logs->head) {
                logs->head = logs->tail = newLog;
            } else {
                logs->tail->next = newLog;
                logs->tail = newLog;
            }
            logs->count++;
        }
        fseek(file, -sizeof(log), SEEK_CUR); // 回退一个记录

        // 读取该卡的交易
        Trade tempTrade;
        while (fread(&tempTrade, sizeof(Trade), 1, file) == 1 && 
               strcmp(tempTrade.cardID, newCard->cardID) == 0) {
            Trade* newTrade = malloc(sizeof(Trade));
            *newTrade = tempTrade;
            newTrade->next = NULL;

            if (!newCard->trade_head) {
                newCard->trade_head = newCard->trade_tail = newTrade;
            } else {
                newCard->trade_tail->next = newTrade;
                newCard->trade_tail = newTrade;
            }

            // 添加到全局交易列表
            if (!trades->head) {
                trades->head = trades->tail = newTrade;
            } else {
                trades->tail->next = newTrade;
                trades->tail = newTrade;
            }
            trades->count++;
        }
        fseek(file, -sizeof(Trade), SEEK_CUR); // 回退一个记录
    }

    fclose(file);
    printf("数据加载成功!\n");
}

// 清除所有数据
void ClearData(Cards* cards, Logs* logs, Trades* trades) {
    // 释放所有卡片及关联数据
    Card* currentCard = cards->head;
    while (currentCard != NULL) {
        Card* nextCard = currentCard->next;
        
        // 释放该卡的日志
        log* currentLog = currentCard->log_head;
        while (currentLog != NULL) {
            log* nextLog = currentLog->next;
            free(currentLog);
            currentLog = nextLog;
        }
        
        // 释放该卡的交易
        Trade* currentTrade = currentCard->trade_head;
        while (currentTrade != NULL) {
            Trade* nextTrade = currentTrade->next;
            free(currentTrade);
            currentTrade = nextTrade;
        }
        
        free(currentCard);
        currentCard = nextCard;
    }
    
    // 释放全局日志列表
    log* globalLog = logs->head;
    while (globalLog != NULL) {
        log* nextLog = globalLog->next;
        free(globalLog);
        globalLog = nextLog;
    }
    
    // 释放全局交易列表
    Trade* globalTrade = trades->head;
    while (globalTrade != NULL) {
        Trade* nextTrade = globalTrade->next;
        free(globalTrade);
        globalTrade = nextTrade;
    }
    
    // 重置所有结构体
    cards->head = cards->tail = NULL;
    cards->count = 0;
    
    logs->head = logs->tail = NULL;
    logs->count = 0;
    
    trades->head = trades->tail = NULL;
    trades->count = 0;
    
    printf("所有数据已清除！\n");
}