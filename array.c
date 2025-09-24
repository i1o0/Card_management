#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<stdbool.h>
#include<ctype.h>

#define MAX_CARDS 1000
#define MAX_LOGS 10000
#define MAX_TRADES 10000

typedef struct {
    char cardID[20];       
    char password[20];     
    double money;           
    int status;            // 卡状态，0表示下线，1表示在线，2表示销户
    time_t openTime;       
    int log_start;         // 日志起始索引
    int log_count;         // 日志数量
    int trade_start;       // 交易起始索引
    int trade_count;       // 交易数量
} Card;

typedef struct {
    char cardID[20];
    time_t login_time;
    time_t logout_time;
} Log;

typedef struct {
    char cardID[20];
    double trade_money;
    int status;             // 交易状态，0表示充值，1表示退费
    time_t time;
} Trade;

typedef struct {
    Card cards[MAX_CARDS];
    int count;
} Cards;

typedef struct {
    Log logs[MAX_LOGS];
    int count;
} Logs;

typedef struct {
    Trade trades[MAX_TRADES];
    int count;
} Trades;

typedef struct {
    bool valid;
    int year;
    int month;
    int day;
    char str_date[20];
} DateValidationResult;

bool AddCard(char* cardID, char* password, double money, Cards* Cards, Trades* Trades, Logs* Logs);
int FindCard(char* cardID, Cards* Cards);
bool DeleteCard(char* cardID, char* password, Cards* Cards, Trades* Trades);
void Login_Card(char* cardID, char* password, Cards* Cards, Logs* Logs, Trades* Trades);
time_t trans_time(char* date_str);
bool is_valid_date(char* date_str);
DateValidationResult get_input_time(const char *prompt, bool is_start_time);
bool AddTrade(int card_index, double money, int status, Cards* Cards, Trades* Trades);
int FindTrade(int card_index, char* start_time, char* end_time, Cards* Cards, Trades* Trades);
int FindLog(int card_index, char* start_time, char* end_time, Cards* Cards, Logs* Logs);
void GetCard(Cards* Cards, Logs* Logs, Trades* Trades);
void SaveData(Cards* cards, Logs* logs, Trades* trades);
void LoadData(Cards* cards, Logs* logs, Trades* trades);
void ClearData(Cards* cards, Logs* logs, Trades* trades);

int main() {
    int choice;
    char cardID[20];
    char password[20];
    char confirm_password[20];
    double money;
    
    Cards Cards = {0};
    Logs Logs = {0};
    Trades Trades = {0};
    
    printf("是否加载数据？(1=是, 0=否): ");
    scanf("%d", &choice);
    if (choice == 1) {
        LoadData(&Cards, &Logs, &Trades);
    } else if (choice == 0) {
        printf("确认不加载数据\n");
    } else {
        printf("输入错误，请重新输入！\n");
        return 0;
    }
    
    while(1) {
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
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                // 添加
                printf("请输入卡号：");
                scanf("%s", cardID);
                if (strlen(cardID) >= 20) {
                    printf("卡号长度不能超过20！\n");
                    break;
                }
                if (FindCard(cardID, &Cards) != -1) {
                    printf("该卡号已存在，请重新输入！\n");
                    break;
                }
                printf("请输入密码：");
                scanf("%s", password);
                printf("请确认密码：");
                scanf("%s", confirm_password);
                if(strcmp(password, confirm_password) != 0) {
                    printf("两次输入的密码不一致，请重新输入！\n");
                    break;
                }
                printf("请输入充值金额：");
                scanf("%lf", &money);
                if (money <= 0) {
                    printf("充值金额必须大于0！");
                    break;
                }
                if (AddCard(cardID, password, money, &Cards, &Trades, &Logs))
                    printf("开卡成功！\n");
                printf("\n");
                break;
                
            case 2:
                // 查询
                printf("请输入卡号：");
                scanf("%s", cardID);
                printf("请选择查询方式：\n");
                printf("1.精确查找\n");
                printf("2.模糊查找\n");
                printf("请输入您的选择：");
                scanf("%d", &choice);
                getchar();
                
                if (choice == 1) {
                    int find_index = FindCard(cardID, &Cards);
                    if (find_index != -1) {
                        printf("卡号：%s\n", Cards.cards[find_index].cardID);
                        printf("余额：%.2f\n", Cards.cards[find_index].money);
                        if (Cards.cards[find_index].status == 0)
                            printf("状态：下线\n");
                        else if (Cards.cards[find_index].status == 1)
                            printf("状态：在线\n");
                        else if (Cards.cards[find_index].status == 2)
                            printf("状态：销户\n");
                    } else {
                        printf("该卡号不存在！\n");
                    }
                } else if (choice == 2) {
                    int found = 0;
                    for (int i = 0; i < Cards.count; i++) {
                        if(strstr(Cards.cards[i].cardID, cardID) != NULL) {
                            printf("-------------\n");
                            printf("卡号：%s\n", Cards.cards[i].cardID);
                            printf("余额：%.2f\n", Cards.cards[i].money);
                            if (Cards.cards[i].status == 0)
                                printf("状态：下线\n");
                            else if (Cards.cards[i].status == 1)
                                printf("状态：在线\n");
                            else if (Cards.cards[i].status == 2)
                                printf("状态：销户\n");
                            found = 1;
                        }
                    }
                    if (!found) {
                        printf("没有找到符合条件的卡！\n");
                    }
                } else {
                    printf("输入错误，请重新输入！\n");
                }
                printf("\n");
                break;
                
            case 3:
                // 注销
                printf("请输入卡号：");
                scanf("%s", cardID);
                printf("请输入密码：");
                scanf("%s", password);
                if (DeleteCard(cardID, password, &Cards, &Trades))
                    printf("销户成功！\n");
                printf("\n");
                break;
                
            case 4:
                // 上机
                printf("请输入卡号：");
                scanf("%s", cardID);
                printf("请输入密码：");
                scanf("%s", password);
                Login_Card(cardID, password, &Cards, &Logs, &Trades);
                printf("\n");
                break;
                
            case 5:
                // 统计
                GetCard(&Cards, &Logs, &Trades);
                printf("\n");
                break;
                
            case 6:
                // 保存数据
                SaveData(&Cards, &Logs, &Trades);
                printf("\n");
                break;
                
            case 7:
                // 清除数据
                ClearData(&Cards, &Logs, &Trades);
                printf("\n");
                break;
                
            case 0:
                // 退出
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

int FindCard(char* cardID, Cards* Cards) {
    for (int i = 0; i < Cards->count; i++) {
        if(strcmp(Cards->cards[i].cardID, cardID) == 0)
            return i;
    }
    return -1;
}

bool AddCard(char* cardID, char* password, double money, Cards* Cards, Trades* Trades, Logs* Logs) {
    if (Cards->count >= MAX_CARDS) {
        printf("卡片数量已达上限！\n");
        return false;
    }
    
    Card* newCard = &Cards->cards[Cards->count];
    strcpy(newCard->cardID, cardID);
    strcpy(newCard->password, password);
    newCard->money = 0;
    newCard->status = 0;
    newCard->openTime = time(NULL);
    newCard->log_start = Logs->count;
    newCard->log_count = 0;
    newCard->trade_start = Trades->count;
    newCard->trade_count = 0;
    
    if (!AddTrade(Cards->count, money, 0, Cards, Trades)) {
        return false;
    }
    
    Cards->count++;
    return true;
}

bool DeleteCard(char* cardID, char* password, Cards* Cards, Trades* Trades) {
    int find_index = FindCard(cardID, Cards);
    if (find_index != -1) {
        if (strcmp(Cards->cards[find_index].password, password) == 0) {
            Cards->cards[find_index].status = 2;
            if (AddTrade(find_index, Cards->cards[find_index].money, 1, Cards, Trades))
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

void Login_Card(char* cardID, char* password, Cards* Cards, Logs* Logs, Trades* Trades) {
    int find_index = FindCard(cardID, Cards);
    if (find_index != -1) {
        if (Cards->cards[find_index].status == 0) {
            if (strcmp(Cards->cards[find_index].password, password) == 0) {
                Cards->cards[find_index].status = 1;
                
                // 添加登录日志
                if (Logs->count >= MAX_LOGS) {
                    printf("日志数量已达上限！\n");
                    return;
                }
                
                Log* newLog = &Logs->logs[Logs->count];
                strcpy(newLog->cardID, cardID);
                newLog->login_time = time(NULL);
                newLog->logout_time = 0;
                
                // 更新卡的日志信息
                if (Cards->cards[find_index].log_count == 0) {
                    Cards->cards[find_index].log_start = Logs->count;
                }
                Cards->cards[find_index].log_count++;
                Logs->count++;
                
                int choice;
                double money;
                while(1) {
                    printf("欢迎卡号：%s 的用户！\n", Cards->cards[find_index].cardID);
                    printf("您的余额为：%.2f\n", Cards->cards[find_index].money);
                    printf("请选择你所需要办理的业务：\n");
                    printf("1.充值\n");
                    printf("2.退费\n");
                    printf("3.查询交易记录\n");
                    printf("4.查询日志\n");
                    printf("5.修改密码\n");
                    printf("0.下机\n");
                    printf("请输入您的选择：");
                    scanf("%d", &choice);
                    getchar();
                    
                    switch(choice) {
                        case 1:
                            // 充值
                            printf("请输入充值金额：");
                            scanf("%lf", &money);
                            if(AddTrade(find_index, money, 0, Cards, Trades))
                                printf("充值成功！\n");
                            printf("\n");
                            break;
                            
                        case 2:
                            // 退款
                            printf("请输入退款金额：");
                            scanf("%lf", &money);
                            if (money > Cards->cards[find_index].money) {
                                printf("退款金额大于余额！\n");
                                break;
                            }
                            if(AddTrade(find_index, money, 1, Cards, Trades))
                                printf("退款成功！\n");
                            printf("\n");
                            break;
                            
                        case 3:
                            // 查询交易记录
                            printf("=== 开始时间 ===\n");
                            DateValidationResult start_time1 = get_input_time("请输入开始时间（格式 yyyy-mm-dd，回车使用默认值 1970-01-01）：", true);
                            printf("\n=== 结束时间 ===\n");
                            DateValidationResult end_time1 = get_input_time("请输入结束时间（格式 yyyy-mm-dd，回车使用默认值 当前日期）：", false);
                            printf("\n=== 输入结果 ===\n");
                            printf("开始时间：%s\n", start_time1.str_date);
                            printf("结束时间：%s\n", end_time1.str_date);
                            
                            int flag_trade = FindTrade(find_index, start_time1.str_date, end_time1.str_date, Cards, Trades);
                            if (flag_trade == 0) {
                                printf("该卡暂无交易记录！\n");
                            } else if (flag_trade == 1) {
                                printf("交易记录如上：\n");
                            } else if (flag_trade == 2) {
                                printf("没有找到符合条件的交易记录！\n");
                            }
                            printf("\n");
                            break;
                            
                        case 4:
                            // 查询日志
                            printf("=== 开始时间 ===\n");
                            DateValidationResult start_time2 = get_input_time("请输入开始时间（格式 yyyy-mm-dd，回车使用默认值 1970-01-01）：", true);
                            printf("\n=== 结束时间 ===\n");
                            DateValidationResult end_time2 = get_input_time("请输入结束时间（格式 yyyy-mm-dd，回车使用默认值 当前日期）：", false);
                            printf("\n=== 输入结果 ===\n");
                            printf("开始时间：%s\n", start_time2.str_date);
                            printf("结束时间：%s\n", end_time2.str_date);
                            
                            int flag_log = FindLog(find_index, start_time2.str_date, end_time2.str_date, Cards, Logs);
                            if (flag_log == 0) {
                                printf("该卡暂无日志记录！\n");
                            } else if (flag_log == 1) {
                                printf("日志记录如上：\n");
                            } else if (flag_log == 2) {
                                printf("没有找到符合条件的日志记录！\n");
                            }
                            printf("\n");
                            break;
                            
                        case 5:
                            // 修改密码
                            printf("请输入新密码：");
                            char new_password[20];
                            scanf("%s", new_password);
                            printf("请确认新密码：");
                            char confirm_new_password[20];
                            scanf("%s", confirm_new_password);
                            if(strcmp(new_password, confirm_new_password) != 0) {
                                printf("两次输入的密码不一致，请重新输入！\n");
                                break;
                            }
                            strcpy(Cards->cards[find_index].password, new_password);
                            printf("密码修改成功！\n");
                            printf("\n");
                            break;
                            
                        case 0:
                            // 下机
                            Cards->cards[find_index].status = 0;
                            // 更新最后一条日志的登出时间
                            for (int i = Logs->count - 1; i >= 0; i--) {
                                if (strcmp(Logs->logs[i].cardID, cardID) == 0) {
                                    Logs->logs[i].logout_time = time(NULL);
                                    break;
                                }
                            }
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
        } else if(Cards->cards[find_index].status == 1) {
            printf("该卡已上机！\n");
        } else if(Cards->cards[find_index].status == 2) {
            printf("该卡已注销或失效！\n");
        }
    } else {
        printf("该卡不存在！\n");
    }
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

bool AddTrade(int card_index, double money, int status, Cards* Cards, Trades* Trades) {
    if (Trades->count >= MAX_TRADES) {
        printf("交易数量已达上限！\n");
        return false;
    }
    
    if (money < 0) {
        printf("交易金额不能为负！\n");
        return false;
    } else if (money == 0) {
        printf("交易金额不能为0！\n");
        return false;
    }
    
    Trade* newTrade = &Trades->trades[Trades->count];
    strcpy(newTrade->cardID, Cards->cards[card_index].cardID);
    newTrade->trade_money = money;
    newTrade->status = status; // 0表示充值，1表示退费
    newTrade->time = time(NULL);
    
    // 更新卡的交易信息
    if (Cards->cards[card_index].trade_count == 0) {
        Cards->cards[card_index].trade_start = Trades->count;
    }
    Cards->cards[card_index].trade_count++;
    
    if (status == 0) {
        Cards->cards[card_index].money += money;
    } else {
        Cards->cards[card_index].money -= money;
    }
    
    Trades->count++;
    return true;
}

int FindTrade(int card_index, char* start_time, char* end_time, Cards* Cards, Trades* Trades) {
    if (Cards->cards[card_index].trade_count == 0) {
        return 0;
    }
    
    int flag = 2;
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
    
    int start = Cards->cards[card_index].trade_start;
    int end = start + Cards->cards[card_index].trade_count;
    
    for (int i = start; i < end; i++) {
        if (Trades->trades[i].time >= start_time_t && Trades->trades[i].time <= (end_time_t + (24 * 60 * 60))) {
            flag = 1;
            char *time_str = ctime(&Trades->trades[i].time);
            time_str[strcspn(time_str, "\n")] = '\0';
            printf("交易时间：%s\n", time_str);   
            if (Trades->trades[i].status == 0) {
                printf("交易类型：充值\n");
                printf("交易金额：%.2f\n", Trades->trades[i].trade_money);
            } else {
                printf("交易类型：退费\n");
                printf("交易金额：%.2f\n", Trades->trades[i].trade_money);
            }
        }
    }
    
    return flag;
}

int FindLog(int card_index, char* start_time, char* end_time, Cards* Cards, Logs* Logs) {
    if (Cards->cards[card_index].log_count == 0) {
        return 0;
    }
    
    int flag = 2;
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
    
    int start = Cards->cards[card_index].log_start;
    int end = start + Cards->cards[card_index].log_count;
    
    for (int i = start; i < end; i++) {
        if (Logs->logs[i].login_time >= start_time_t && Logs->logs[i].login_time <= (end_time_t + (24 * 60 * 60))) {
            char *time_str = ctime(&Logs->logs[i].login_time);
            time_str[strcspn(time_str, "\n")] = '\0';
            printf("登录时间：%s\n", time_str);
            if (Logs->logs[i].logout_time == 0) {
                printf("登出时间：尚未下机\n");
            } else {
                printf("登出时间：%s", ctime(&Logs->logs[i].logout_time));
            }
            printf("\n");
            flag = 1;
        }
    }
    
    return flag;
}

void GetCard(Cards* Cards, Logs* Logs, Trades* Trades) {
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
    
    while(1) {
        printf("请选择统计类型：\n");
        printf("1.开卡情况统计\n");
        printf("2.交易情况统计\n");
        printf("3.日志情况统计\n");
        printf("0.返回上一级\n");
        printf("请输入您的选择：");
        scanf("%d", &choice);
        getchar();
        
        switch(choice) {
            case 1: {
                // 开卡情况统计
                printf("\n%s\n", title);
                printf("--------------------------------\n");
                printf("卡号\t开卡时间\t\t首次充值金额\n");
                printf("--------------------------------\n");
                
                int count1 = 0;
                double total = 0;
                
                for (int i = 0; i < Cards->count; i++) {
                    if (Cards->cards[i].openTime >= start_time_t && Cards->cards[i].openTime <= (end_time_t + (24 * 60 * 60))) {
                        // 格式化开卡时间
                        char openTimeStr[20];
                        struct tm *tm_open = localtime(&Cards->cards[i].openTime);
                        strftime(openTimeStr, sizeof(openTimeStr), "%Y-%m-%d %H:%M:%S", tm_open);
                        
                        // 获取首次交易金额
                        double first_trade = 0;
                        if (Cards->cards[i].trade_count > 0) {
                            first_trade = Trades->trades[Cards->cards[i].trade_start].trade_money;
                        }
                        
                        printf("%s\t%s\t%.2f\n", 
                               Cards->cards[i].cardID, 
                               openTimeStr, 
                               first_trade);
                        
                        count1++;
                        total += first_trade;
                    }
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
                
                int count2 = 0;
                double total_add = 0, total_refund = 0;
                
                for (int i = 0; i < Trades->count; i++) {
                    if (Trades->trades[i].time >= start_time_t && Trades->trades[i].time <= (end_time_t + (24 * 60 * 60))) {
                        // 格式化交易时间
                        char tradeTimeStr[20];
                        struct tm *tm_trade = localtime(&Trades->trades[i].time);
                        strftime(tradeTimeStr, sizeof(tradeTimeStr), "%Y-%m-%d %H:%M:%S", tm_trade);
                        
                        printf("%s\t%s\t%s\t%.2f\n", 
                               Trades->trades[i].cardID, 
                               tradeTimeStr,
                               Trades->trades[i].status == 0 ? "充值" : "退费",
                               Trades->trades[i].trade_money);
                        
                        count2++;
                        if (Trades->trades[i].status == 0) {
                            total_add += Trades->trades[i].trade_money;
                        } else {
                            total_refund += Trades->trades[i].trade_money;
                        }
                    }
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
                
                int count3 = 0;
                
                for (int i = 0; i < Logs->count; i++) {
                    if (Logs->logs[i].login_time >= start_time_t && Logs->logs[i].login_time <= (end_time_t + (24 * 60 * 60))) {
                        // 格式化登录时间
                        char loginTimeStr[20], logoutTimeStr[20];
                        struct tm *tm_login = localtime(&Logs->logs[i].login_time);
                        strftime(loginTimeStr, sizeof(loginTimeStr), "%Y-%m-%d %H:%M:%S", tm_login);
                        
                        if (Logs->logs[i].logout_time == 0) {
                            strcpy(logoutTimeStr, "尚未登出");
                        } else {
                            struct tm *tm_logout = localtime(&Logs->logs[i].logout_time);
                            strftime(logoutTimeStr, sizeof(logoutTimeStr), "%Y-%m-%d %H:%M:%S", tm_logout);
                        }
                        
                        printf("%s\t%s\t%s\n", 
                               Logs->logs[i].cardID, 
                               loginTimeStr,
                               logoutTimeStr);
                        
                        count3++;
                    }
                }
                
                printf("------------------------------------------------\n");
                printf("合计\n");
                printf("登录记录总数：%d\n", count3);
                printf("------------------------------------------------\n");
                break;
            }
                
            case 0:
                // 退出
                printf("欢迎下次使用！\n");
                return;
                
            default:
                printf("输入错误，请重新输入！\n");
                break;
        }
    }
}

void SaveData(Cards* cards, Logs* logs, Trades* trades) {
    FILE* file = fopen("card_system.dat", "wb");
    if (!file) {
        printf("无法打开文件进行保存!\n");
        return;
    }

    // 保存卡片数量
    fwrite(&cards->count, sizeof(int), 1, file);
    // 保存所有卡片
    fwrite(cards->cards, sizeof(Card), cards->count, file);
    
    // 保存日志数量
    fwrite(&logs->count, sizeof(int), 1, file);
    // 保存所有日志
    fwrite(logs->logs, sizeof(Log), logs->count, file);
    
    // 保存交易数量
    fwrite(&trades->count, sizeof(int), 1, file);
    // 保存所有交易
    fwrite(trades->trades, sizeof(Trade), trades->count, file);

    fclose(file);
    printf("数据保存成功!\n");
}

void LoadData(Cards* cards, Logs* logs, Trades* trades) {
    FILE* file = fopen("card_system.dat", "rb");
    if (!file) {
        printf("没有找到保存的数据文件!\n");
        return;
    }

    // 读取卡片数量
    fread(&cards->count, sizeof(int), 1, file);
    // 读取所有卡片
    fread(cards->cards, sizeof(Card), cards->count, file);
    
    // 读取日志数量
    fread(&logs->count, sizeof(int), 1, file);
    // 读取所有日志
    fread(logs->logs, sizeof(Log), logs->count, file);
    
    // 读取交易数量
    fread(&trades->count, sizeof(int), 1, file);
    // 读取所有交易
    fread(trades->trades, sizeof(Trade), trades->count, file);

    fclose(file);
    printf("数据加载成功!\n");
}

void ClearData(Cards* cards, Logs* logs, Trades* trades) {
    cards->count = 0;
    logs->count = 0;
    trades->count = 0;
    printf("所有数据已清除！\n");
}