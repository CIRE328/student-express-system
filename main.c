#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
    #include <direct.h>
    #include <windows.h>
    #define MKDIR(dir) _mkdir(dir)
    #define CLEAR_SCREEN system("cls")
#else
    #include <sys/stat.h>
    #include <sys/types.h>
    #define MKDIR(dir) mkdir(dir, 0755)
    #define CLEAR_SCREEN system("clear")
#endif

#define CHECK_NULL(ptr, msg) \
    do { \
        if ((ptr) == NULL) { \
            printf("错误: %s\n", (msg)); \
            return NULL; \
        } \
    } while(0)

#define CHECK_FILE(fp, filename, msg) \
    do { \
        if ((fp) == NULL) { \
            printf("错误: 无法打开文件 %s (%s)\n", (filename), (msg)); \
            return; \
        } \
    } while(0)

#define SAFE_MALLOC(ptr, type, size, msg) \
    do { \
        (ptr) = (type)malloc((size)); \
        if ((ptr) == NULL) { \
            printf("错误: %s\n", (msg)); \
            return NULL; \
        } \
    } while(0)

typedef struct student {
    char name[20];
    int id;
    char phone[20];
    char address[50];
    struct student* next;
} student;

typedef struct express {
    unsigned long long number;
    char origin[100];
    char terminus[100];
    char company[10];
    float cost;
    int type;
    int receive;
    unsigned long long id;
    struct express* next;
} express;

student *student_head = NULL;
express *express_head = NULL;

void init_system();
void cleanup_system();
void display_main_menu();
void display_student_menu();
void display_express_menu();
void display_statistics_menu();
void display_file_menu();

student* create_student();
express* create_express();

void count_students();
void count_expresses();
void find_express_by_number_or_id();
void sort_expresses_by_location();

void save_students_to_file(student *head, const char *filename);
student* load_students_from_file(const char *filename);
void save_expresses_to_file(express *head, const char *filename);
express* load_expresses_from_file(const char *filename);
void backup_data();
void restore_data();
void create_directory(const char *path);
void manual_save();

void press_any_key_to_continue();
void print_header(const char *title);

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void safe_input_string(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

int safe_input_int(const char *prompt) {
    int value;
    char input[50];

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) != NULL) {
            if (sscanf(input, "%d", &value) == 1) {
                return value;
            }
        }
        printf("输入无效，请重新输入！\n");
    }
}

unsigned long long safe_input_ull(const char *prompt) {
    unsigned long long value;
    char input[50];

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) != NULL) {
            if (sscanf(input, "%llu", &value) == 1) {
                return value;
            }
        }
        printf("输入无效，请重新输入！\n");
    }
}

float safe_input_float(const char *prompt) {
    float value;
    char input[50];

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) != NULL) {
            if (sscanf(input, "%f", &value) == 1) {
                return value;
            }
        }
        printf("输入无效，请重新输入！\n");
    }
}

void create_directory(const char *path) {
    if (MKDIR(path) != 0) {
        #ifdef _WIN32
            if (errno != EEXIST) {
                printf("警告：创建目录 %s 失败\n", path);
            }
        #else
            if (errno != EEXIST) {
                printf("警告：创建目录 %s 失败\n", path);
            }
        #endif
    }
}

void init_system() {
    create_directory("backup");
    printf("系统初始化完成！\n");
}

void cleanup_system(){
    save_students_to_file(student_head, "student.txt");
    save_expresses_to_file(express_head, "express.txt");

    student *current_student = student_head;
    while (current_student != NULL) {
        student *next = current_student->next;
        free(current_student);
        current_student = next;
    }

    express *current_express = express_head;
    while (current_express != NULL) {
        express *next = current_express->next;
        free(current_express);
        current_express = next;
    }
    express_head = NULL;
    printf("系统清理完成！\n");
}

void press_any_key_to_continue() {
    printf("\n按任意键继续...");
    clear_input_buffer();
}

void print_header(const char *title) {
    CLEAR_SCREEN;
    printf("========================================\n");
    printf("%s\n", title);
    printf("========================================\n");
}

void display_main_menu(){
    int choice;

    do{
        print_header("学生快递收寄统计系统");
        printf("1. 学生信息管理\n");
        printf("2. 快递信息管理\n");
        printf("3. 统计与排序操作\n");
        printf("4. 数据文件操作\n");
        printf("0. 退出系统\n");
        printf("========================================\n");
        printf("请选择操作: ");

        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                display_student_menu();
                break;
            case 2:
                display_express_menu();
                break;
            case 3:
                display_statistics_menu();
                break;
            case 4:
                display_file_menu();
                break;
            case 0:
                printf("正在退出系统...\n");
                break;
            default:
                printf("无效的选择，请重新输入！\n");
        }
        if (choice != 0) {
            press_any_key_to_continue();
        }
    } while (choice != 0);
}

student* creatstudent() {
    student* newstudent = (student*)malloc(sizeof(student));
    if (newstudent == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }
    newstudent->next = NULL;
    return newstudent;
}

void inputstudent(student** head) {
    print_header("添加学生信息");
    student* newstudent = creatstudent();
    if (newstudent == NULL) return;

    safe_input_string("姓名: ", newstudent->name, sizeof(newstudent->name));
    newstudent->id = safe_input_int("学号: ");
    safe_input_string("电话号码: ", newstudent->phone, sizeof(newstudent->phone));
    safe_input_string("地址: ", newstudent->address, sizeof(newstudent->address));

    if(*head == NULL) {
        *head = newstudent;
        newstudent->next = NULL;
        return;
    }else{
    student* temp = *head;
    while(temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newstudent;
    newstudent->next = NULL;
  }
    save_students_to_file(*head, "student.txt");
    printf("\n学生信息添加成功！\n");
}

void deletestudent(student** head) {
    print_header("删除学生信息");

    if (*head == NULL) {
        printf("学生列表为空！\n");
        return;
    }

    int N = safe_input_int("请输入要删除的学生学号: ");

    student* temp = *head;
    student* prev = NULL;

    while (temp != NULL && temp->id != N) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("未找到学号为 %d 的学生！\n", N);
        return;
    }
char confirm;
    printf("确认删除学生 %s (学号: %d) 吗？(y/n): ", temp->name, temp->id);
    scanf(" %c", &confirm);
    clear_input_buffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("取消删除操作。\n");
        return;
    }

    if (prev == NULL) {
        student_head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    save_students_to_file(student_head, "student.txt");
    printf("成功删除学号为 %d 的学生！\n", N);
}

void findstudent(student** head) {
    print_header("查找学生信息");

    if (*head == NULL) {
        printf("学生列表为空！\n");
        return;
    }

    int X = safe_input_int("请输入要查找的学生学号: ");

    student* temp = *head;
    while(temp != NULL && temp->id != X) {
        temp = temp->next;
    }

    if(temp == NULL) {
         printf("未找到学号为 %d 的学生！\n", X);
         return;
    }

    printf("找到学生信息：\n");
    printf("姓名：%s\n", temp->name);
    printf("学号：%d\n", temp->id);
    printf("电话号码：%s\n", temp->phone);
    printf("地址：%s\n", temp->address);
}

void changenamestudent(student** head) {
    print_header("修改学生姓名");

    if (student_head == NULL) {
        printf("学生列表为空！\n");
        return;
    }

    int X = safe_input_int("请输入要修改的学生学号: ");

    student* temp = *head;
    while(temp != NULL && temp->id != X) {
        temp = temp->next;
    }

    if(temp == NULL) {
        printf("未找到学号为 %d 的学生！\n", X);
        return;
    }

    printf("当前姓名: %s\n", temp->name);
    safe_input_string("请输入修改后的姓名: ", temp->name, sizeof(temp->name));
    save_students_to_file(*head, "student.txt");
    printf("姓名修改成功！\n");
}

void changephonestudent(student** head) {
    print_header("修改学生电话");

    if (student_head == NULL) {
        printf("学生列表为空！\n");
        return;
    }

    int X = safe_input_int("请输入要修改的学生学号: ");

    student* temp = *head;
    while(temp != NULL && temp->id != X) {
        temp = temp->next;
    }

    if(temp == NULL) {
        printf("未找到学号为 %d 的学生！\n", X);
        return;
    }

    printf("当前电话: %s\n", temp->phone);
    safe_input_string("请输入修改后的电话: ", temp->phone, sizeof(temp->phone));
    save_students_to_file(*head, "student.txt");
    printf("电话修改成功！\n");
}

void changeaddressstudent(student** head) {
    print_header("修改学生地址");

    if (student_head == NULL) {
        printf("学生列表为空！\n");
        return;
    }

    int X = safe_input_int("请输入要修改的学生学号: ");

    student* temp = *head;
    while(temp != NULL && temp->id != X) {
        temp = temp->next;
    }

    if(temp == NULL) {
        printf("未找到学号为 %d 的学生！\n", X);
        return;
    }

    printf("当前地址: %s\n", temp->address);
    safe_input_string("请输入修改后的地址: ", temp->address, sizeof(temp->address));
    save_students_to_file(*head, "student.txt");
    printf("地址修改成功！\n");
}

void save_students_to_file(student *head, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法打开文件 %s 进行保存！\n", filename);
        return;
    }

    student *current = head;
    int count = 1;

    while (current != NULL) {
        fprintf(fp, "第%d个学生信息\n", count++);
        fprintf(fp, "姓名: %s\n", current->name);
        fprintf(fp, "学号: %d\n", current->id);
        fprintf(fp, "电话号码: %s\n", current->phone);
        fprintf(fp, "地址: %s\n", current->address);
        fprintf(fp, "------------------------\n");
        current = current->next;
    }

    fclose(fp);
    printf("学生数据已保存到 %s (共%d条记录)\n", filename, count-1);
}

void display_student_change_menu(){
    int choice;

    do {
        print_header("学生信息修改");
        printf("1. 修改姓名\n");
        printf("2. 修改电话\n");
        printf("3. 修改地址\n");
        printf("0. 返回上级菜单\n");
        printf("请选择: ");

        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                changenamestudent(&student_head);
                break;
            case 2:
                changephonestudent(&student_head);
                break;
            case 3:
                changeaddressstudent(&student_head);
                break;
            case 0:
                return;
            default:
                printf("无效的选择！\n");
        }

        if (choice != 0) {
            press_any_key_to_continue();
        }
    } while (choice != 0);
}

void display_student_menu() {
    int choice;

    do {
        print_header("学生信息管理");
        printf("1. 添加学生信息\n");
        printf("2. 删除学生信息\n");
        printf("3. 修改学生信息\n");
        printf("4. 查找学生信息\n");
        printf("0. 返回主菜单\n");
        printf("请选择: ");

        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                inputstudent(&student_head);
                break;
            case 2:
                deletestudent(&student_head);
                break;
            case 3:
                display_student_change_menu();
                break;
            case 4:
                findstudent(&student_head);
                break;
            case 0:
                return;
            default:
                printf("无效的选择！\n");
        }

        if (choice != 0) {
            press_any_key_to_continue();
        }
    } while (choice != 0);
}

express* create_express() {
    express* new_express = (express*)malloc(sizeof(express));
    CHECK_NULL(new_express, "内存分配失败！");
    new_express->next = NULL;
    return new_express;
}

void add_express() {
    print_header("添加快递信息");

    express* new_express = create_express();
    if (new_express == NULL) return;

    new_express->number = safe_input_ull("快递单号(数字部分): ");
    safe_input_string("发货地: ", new_express->origin, sizeof(new_express->origin));
    safe_input_string("收货地: ", new_express->terminus, sizeof(new_express->terminus));
    safe_input_string("快递公司: ", new_express->company, sizeof(new_express->company));
    new_express->cost = safe_input_float("运费: ");

    printf("种类(寄出为0,收到为1): ");
    new_express->type = safe_input_int("");
    while (new_express->type != 0 && new_express->type != 1) {
        printf("请输入0或1: ");
        new_express->type = safe_input_int("");
    }

    printf("寄出位置(0)存放位置(1-9999): ");
    new_express->receive = safe_input_int("");
    while (new_express->receive < 0 || new_express->receive > 9999) {
        printf("请输入0-9999之间的数字: ");
        new_express->receive = safe_input_int("");
      }

    new_express->id = safe_input_ull("寄/收件人学号: ");

    if (express_head == NULL) {
        express_head = new_express;
    } else {
        express* temp = express_head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_express;
    }

    save_expresses_to_file(express_head, "express.txt");
    printf("\n快递信息添加成功！\n");
}

void find_express () {
    print_header("查找快递信息");

    if (express_head == NULL) {
        printf("快递列表为空，无法查找！\n");
        return;
    }

    printf("查找方式：\n");
    printf("1. 按快递单号查找\n");
    printf("2. 按学号查找\n");
    printf("请选择: ");
    int choice = safe_input_int("");

    unsigned long long search_id;
    if (choice == 1) {
        search_id = safe_input_ull("请输入要查找的快递单号: ");
    } else if (choice == 2) {
        search_id = safe_input_ull("请输入要查找的学号: ");
    } else {
        printf("无效的选择！\n");
        return;
    }

    express *current = express_head;
    int found = 0;

    while (current != NULL) {
        if ((choice == 1 && current->number == search_id) ||
            (choice == 2 && current->id == search_id)) {
            printf("\n=== 查找结果 ===\n");
            printf("快递单号：%llu\n", current->number);
            printf("发货地址：%s\n", current->origin);
            printf("收货地址：%s\n", current->terminus);
            printf("快递公司：%s\n", current->company);
            printf("运费：%.2f\n", current->cost);
            printf("种类：%s\n", current->type == 0 ? "收到" : "寄出");
            printf("快递存放位置：%d\n", current->receive);
            printf("寄/收件人学号：%llu\n", current->id);
            printf("------------------------\n");
            found = 1;
            break;
        }
        current = current->next;
    }

    if (!found) {
        printf("未找到学号为 %llu 的快递信息！\n", search_id);
    }
}

void save_expresses_to_file(express *head, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法打开文件 %s 进行保存！\n", filename);
        return;
    }

    express *current = head;
    int count = 1;

    while (current != NULL) {
        fprintf(fp, "第%d个快递信息\n", count++);
        fprintf(fp, "快递单号: %llu\n", current->number);
        fprintf(fp, "发货地: %s\n", current->origin);
        fprintf(fp, "收货地: %s\n", current->terminus);
        fprintf(fp, "快递公司: %s\n", current->company);
        fprintf(fp, "运费: %.2f\n", current->cost);
        fprintf(fp, "种类: %d\n", current->type);
        fprintf(fp, "位置: %d\n", current->receive);
        fprintf(fp, "学号: %llu\n", current->id);
        fprintf(fp, "------------------------\n");
        current = current->next;
    }

    fclose(fp);
    printf("快递数据已保存到 %s (共%d条记录)\n", filename, count-1);
}

void change_express() {
    print_header("修改快递信息");

    if (express_head == NULL) {
        printf("快递列表为空，无法修改！\n");
        return;
    }

    unsigned long long search_id = safe_input_ull("请输入要修改的寄/收件人学号: ");

    express* current = express_head;
    int found_count = 0;
    express* found_nodes[100];

    while (current != NULL) {
        if (current->id == search_id) {
            found_nodes[found_count] = current;
            found_count++;
        }
        current = current->next;
    }

    if (found_count == 0) {
        printf("未找到学号为 %llu 的快递信息！\n", search_id);
        return;
    }

    printf("找到 %d 个学号为 %llu 的快递\n", found_count, search_id);
    for (int i = 0; i < found_count; i++) {
        printf("[快递 %d]\n", i + 1);
        printf("单号: %llu\n", found_nodes[i]->number);
        printf("发货地: %s\n", found_nodes[i]->origin);
        printf("收货地: %s\n", found_nodes[i]->terminus);
        printf("种类: %s\n", found_nodes[i]->type == 0 ? "寄出" : "收到");
        printf("位置: %d\n", found_nodes[i]->receive);
        printf("------------------------\n");
    }

    int choice;
    if (found_count > 1) {
        printf("请输入要修改的快递编号（1-%d）: ", found_count);
        scanf("%d", &choice);
        if (choice < 1 || choice > found_count) {
            printf("无效的选择！\n");
            return;
        }
    } else {
        choice = 1;
    }

    express* target = found_nodes[choice - 1];

    printf("请选择要修改的字段：\n");
    printf("1. 存放位置（当前: %d）\n", target->receive);

    if (target->type == 0) {
        printf("2. 收货地（当前: %s）\n", target->terminus);
    } else {
        printf("2. 收货地（当前: %s）[此快递为收到状态，不可修改收货地]\n", target->terminus);
    }

    int field_choice = safe_input_int("");

    switch (field_choice) {
        printf("请输入新的存放位置（0-9999）: ");
            target->receive = safe_input_int("");
            while (target->receive < 0 || target->receive > 9999) {
                printf("请输入0-9999之间的数字: ");
                target->receive = safe_input_int("");
            }
            printf("存放位置修改成功！\n");
            break;
        case 2:
            if (target->type == 0) {
                safe_input_string("请输入新的收货地: ", target->terminus, sizeof(target->terminus));
                printf("收货地修改成功！\n");
            } else {
                printf("此快递为收到状态，不可修改收货地！\n");
                return;
            }
            break;
        case 3:
            target->cost = safe_input_float("请输入新的运费: ");
            printf("运费修改成功！\n");
            break;

        default:
            printf("无效的选择！\n");
            return;
    }

    save_expresses_to_file(express_head, "express.txt");
        printf("修改已保存！\n");
}


void del_express() {
    print_header("删除快递信息");

    if (express_head == NULL) {
        printf("快递列表为空，无法删除！\n");
        return;
    }

    unsigned long long search_id = safe_input_ull("请输入要删除的寄/收件人学号: ");

    express* current = express_head;
    express* prev = NULL;
    int found_count = 0;
    express* found_nodes[100];

    while (current != NULL) {
        if (current->id == search_id) {
            found_nodes[found_count] = current;
            found_count++;
        }
        current = current->next;
    }

    if (found_count == 0) {
        printf("未找到学号为 %llu 的快递信息！\n", search_id);
        return;
    }

    printf("找到 %d 个学号为 %llu 的快递\n", found_count, search_id);
    for (int i = 0; i < found_count; i++) {
        printf("[快递 %d]\n", i + 1);
        printf("单号: %llu\n", found_nodes[i]->number);
        printf("发货地: %s\n", found_nodes[i]->origin);
        printf("收货地: %s\n", found_nodes[i]->terminus);
        printf("快递公司: %s\n", found_nodes[i]->company);
        printf("种类: %s\n", found_nodes[i]->type == 0 ? "寄出" : "收到");
        printf("\n");
    }

    int choice;
    if (found_count > 1) {
        printf("请输入要删除的快递编号（1-%d）: ", found_count);
        scanf("%d", &choice);
        if (choice < 1 || choice > found_count) {
            printf("无效的选择！\n");
            return;
        }
    } else {
        choice = 1;
    }

    express* target = found_nodes[choice - 1];

    char confirm;
    printf("确认删除该快递吗？(y/n): ");
    scanf(" %c", &confirm);
    clear_input_buffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("取消删除操作。\n");
        return;
    }

    current = express_head;
    prev = NULL;

    while (current != NULL && current != target) {
        prev = current;
        current = current->next;
    }

    if (prev == NULL) {
        express_head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
    printf("快递删除成功！\n");
    save_expresses_to_file(express_head, "express.txt");
}


void display_express_menu() {
    int choice;

    do {
        print_header("快递信息管理");
        printf("1. 添加快递信息\n");
        printf("2. 删除快递信息\n");
        printf("3. 更改快递信息\n");
        printf("4. 查找快递信息\n");
        printf("0. 返回主菜单\n");
        printf("请选择: ");

        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_express();
                break;
            case 2:
                del_express();
                break;
            case 3:
                change_express();
                break;
            case 4:
                find_express();
                break;
            case 0:
                return;
            default:
                printf("无效的选择！\n");
        }

        if (choice != 0) {
            press_any_key_to_continue();
        }
    } while (choice != 0);
}

void statisticallstudent() {
    print_header("学生统计");

    student *current = student_head;
    int count = 0;

    while (current != NULL) {
        count++;
        current = current->next;
    }

    printf("学生总人数：%d人\n", count);
}

void statisticallexpress() {
    print_header("快递统计");

    express *current = express_head;
    int send_count = 0;
    int receive_count = 0;
    float total_cost = 0.0;

    while (current != NULL) {
        if (current->type == 0) {
            send_count++;
        } else {
            receive_count++;
        }
        total_cost += current->cost;
        current = current->next;
    }

    printf("快递总数：%d 件\n", send_count + receive_count);
    printf("寄出快递：%d 件\n", send_count);
    printf("收到快递：%d 件\n", receive_count);
    printf("总运费：%.2f 元\n", total_cost);
}

void sort_students_by_id() {
    print_header("按学号排序学生信息");

    if (student_head == NULL || student_head->next == NULL) {
        printf("学生列表为空或只有一个学生，无需排序！\n");
        return;
    }

    int total_count = 0;
    student *temp = student_head;
    while (temp != NULL) {
        total_count++;
        temp = temp->next;
    }

    printf("当前共有 %d 名学生\n", total_count);

    printf("\n请选择排序顺序：\n");
    printf("1. 升序排序\n");
    printf("2. 降序排序\n");
    printf("请选择 (1或2): ");

    int order_choice;
    if (scanf("%d", &order_choice) != 1) {
        printf("输入无效，将使用默认升序排序。\n");
        order_choice = 1;
    }
    clear_input_buffer();

    if (order_choice != 1 && order_choice != 2) {
        printf("无效的选择，将使用默认升序排序。\n");
        order_choice = 1;
    }

    const char *order_str = (order_choice == 1) ? "升序" : "降序";
    printf("正在按学号进行%s排序...\n", order_str);

    student *sorted = NULL;

    student *current = student_head;
    int sorted_count = 0;

    while (current != NULL) {
        student *next = current->next;

        if (sorted == NULL) {
            current->next = NULL;
            sorted = current;
        } else {
            student *search = sorted;
            student *prev = NULL;
            int found_position = 0;

            while (search != NULL && !found_position) {
                if (order_choice == 1) {
                    if (current->id < search->id) {
                        if (prev == NULL) {
                            current->next = sorted;
                            sorted = current;
                        } else {
                            prev->next = current;
                            current->next = search;
                        }
                        found_position = 1;
                    }
                } else {
                    if (current->id > search->id) {
                        if (prev == NULL) {
                            current->next = sorted;
                            sorted = current;
                        } else {
                            prev->next = current;
                            current->next = search;
                        }
                        found_position = 1;
                    }
                }

                prev = search;
                search = search->next;
            }

            if (!found_position) {
                prev->next = current;
                current->next = NULL;
            }
        }current = next;
    }
    save_students_to_file(student_head, "student.txt");

    printf("排序完成！学生已按学号%s排序\n", order_str);
    printf("学生总数: %d\n", total_count);
}
void sort_expresses_by_location() {
    print_header("按位置排序快递信息");

    if (express_head == NULL || express_head->next == NULL) {
        printf("快递列表为空或只有一个快递，无需排序！\n");
        return;
    }

    int total_count = 0;
    express *temp = express_head;
    while (temp != NULL) {
        total_count++;
        temp = temp->next;
    }

    printf("当前共有 %d 个快递记录\n", total_count);

    printf("\n请选择排序顺序：\n");
    printf("1. 升序排序\n");
    printf("2. 降序排序\n");
    printf("请选择 (1或2): ");

    int order_choice;
    if (scanf("%d", &order_choice) != 1) {
        printf("输入无效，将使用默认升序排序。\n");
        order_choice = 1;
    }
    clear_input_buffer();

    if (order_choice != 1 && order_choice != 2) {
        printf("无效的选择，将使用默认升序排序。\n");
        order_choice = 1;
    }

    const char *order_str = (order_choice == 1) ? "升序" : "降序";
    printf("正在按位置进行%s排序...\n", order_str);

    express *sorted = NULL;

    express *current = express_head;
    int sorted_count = 0;

    while (current != NULL) {
        express *next = current->next;

        if (sorted == NULL) {
            current->next = NULL;
            sorted = current;
        } else {
            express *search = sorted;
            express *prev = NULL;
            int found_position = 0;

            while (search != NULL && !found_position) {
                if (order_choice == 1) {
                    if (current->receive < search->receive) {

                        if (prev == NULL) {

                            current->next = sorted;
                            sorted = current;
                        } else {
                            prev->next = current;
                            current->next = search;
                        }
                        found_position = 1;
                    }
                } else {
                    if (current->receive > search->receive) {

                        if (prev == NULL) {

                            current->next = sorted;
                            sorted = current;
                        } else {
                            prev->next = current;
                            current->next = search;
                        }
                        found_position = 1;
                    }
                }

                prev = search;
                search = search->next;
            }

            if (!found_position) {
                prev->next = current;
                current->next = NULL;
            }
        }current = next;
    }
    save_expresses_to_file(express_head, "express.txt");

    printf("排序完成！快递已按位置%s排序\n", order_str);
    printf("快递总数: %d\n", total_count);

    if (express_head != NULL) {
        express *display_current = express_head;
        int prev_location = -1;
        int location_count = 0;
        int unique_locations = 0;

        printf("\n位置分布统计:\n");

        while (display_current != NULL) {
            if (display_current->receive != prev_location) {
                if (prev_location != -1) {
                    printf("位置 %4d: %3d 个快递\n", prev_location, location_count);
                    unique_locations++;
                }
                prev_location = display_current->receive;
                location_count = 1;
            } else {
                location_count++;
            }
            display_current = display_current->next;
        }

        if (prev_location != -1) {
            printf("位置 %4d: %3d 个快递\n", prev_location, location_count);
            unique_locations++;
        }
        printf("共有 %d 个不同的存放位置\n", unique_locations);
    }
}

void display_statistics_menu() {
    int choice;

    do {
        print_header("统计与排序操作");
        printf("1. 统计学生总人数\n");
        printf("2. 统计快递总数\n");
        printf("3. 按学号排序学生信息\n");
        printf("4. 按位置排序快递信息\n");
        printf("0. 返回主菜单\n");
        printf("请选择: ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                statisticallstudent();
                break;
            case 2:
                statisticallexpress();
                break;
            case 3:
                sort_students_by_id();
                break;
            case 4:
                sort_expresses_by_location();
                break;
            case 0:
                return;
            default:
                printf("无效的选择！\n");
        }

        if (choice != 0) {
            press_any_key_to_continue();
        }
    } while (choice != 0);
}

student* load_students_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("未找到文件 %s，将创建新文件\n", filename);
        return NULL;
    }

    student *head = NULL;
    student *tail = NULL;
    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "第") != NULL && strstr(line, "个学生信息") != NULL) {
            student *new_student = (student*)malloc(sizeof(student));
            if (new_student == NULL) {
                printf("内存分配失败！\n");
                fclose(fp);
                return head;
            }
            memset(new_student, 0, sizeof(student));
            new_student->next = NULL;

            int items_read = 0;
            while (items_read < 4) {
                if (fgets(line, sizeof(line), fp) == NULL) {
                    break;
                }
                if (strstr(line, "----------------") != NULL) {
                    continue;
                }

                if (strstr(line, "姓名:") != NULL) {
                    char *colon = strchr(line, ':');
                    if (colon) {
                        colon++;
                        while (*colon == ' ') colon++;
                        colon[strcspn(colon, "\n")] = 0;
                        strncpy(new_student->name, colon, sizeof(new_student->name) - 1);
                    }
                    items_read++;
                } else if (strstr(line, "学号:") != NULL) {
                    sscanf(line, "学号: %d", &new_student->id);
                    items_read++;
                } else if (strstr(line, "电话号码:") != NULL) {
                    char *colon = strchr(line, ':');
                    if (colon) {
                        colon++;
                        while (*colon == ' ') colon++;
                        colon[strcspn(colon, "\n")] = 0;
                        strncpy(new_student->phone, colon, sizeof(new_student->phone) - 1);
                    }
                    items_read++;
                } else if (strstr(line, "地址:") != NULL) {
                    char *colon = strchr(line, ':');
                    if (colon) {
                        colon++;
                        while (*colon == ' ') colon++;
                        colon[strcspn(colon, "\n")] = 0;
                        strncpy(new_student->address, colon, sizeof(new_student->address) - 1);
                    }
                    items_read++;
                }
            }

            if (head == NULL) {
                head = new_student;
                tail = new_student;
            } else {
                tail->next = new_student;
                tail = new_student;
            }
        }
    }

    fclose(fp);
    printf("从 %s 加载了学生数据\n", filename);
    return head;
}

express* load_expresses_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("未找到文件 %s，将创建新文件\n", filename);
        return NULL;
    }
    express *head = NULL;
    express *tail = NULL;
    char line[256];
    int line_count = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "第") != NULL && strstr(line, "个快递信息") != NULL) {
            express *new_express = (express*)malloc(sizeof(express));
            if (new_express == NULL) {
                printf("内存分配失败！\n");
                fclose(fp);
                return head;
            }

            memset(new_express, 0, sizeof(express));
            new_express->next = NULL;

            int items_read = 0;
            while (items_read < 8) {
                if (fgets(line, sizeof(line), fp) == NULL) {
                    break;
                }

                if (strstr(line, "----------------") != NULL) {
                    continue;
                }

                if (strstr(line, "快递单号:") != NULL) {
                    sscanf(line, "快递单号: %llu", &new_express->number);
                    items_read++;
                } else if (strstr(line, "发货地:") != NULL) {
                    char *colon = strchr(line, ':');
                    if (colon) {
                        colon++;
                        while (*colon == ' ') colon++;
                        colon[strcspn(colon, "\n")] = 0;
                        strncpy(new_express->origin, colon, sizeof(new_express->origin) - 1);
                    }
                    items_read++;
                } else if (strstr(line, "收货地:") != NULL) {
                    char *colon = strchr(line, ':');
                    if (colon) {
                        colon++;
                        while (*colon == ' ') colon++;
                        colon[strcspn(colon, "\n")] = 0;
                        strncpy(new_express->terminus, colon, sizeof(new_express->terminus) - 1);
                    }
                    items_read++;
                } else if (strstr(line, "快递公司:") != NULL) {
                    char *colon = strchr(line, ':');
                    if (colon) {
                        colon++;
                        while (*colon == ' ') colon++;
                        colon[strcspn(colon, "\n")] = 0;
                        strncpy(new_express->company, colon, sizeof(new_express->company) - 1);
                    }
                    items_read++;
                } else if (strstr(line, "运费:") != NULL) {
                    sscanf(line, "运费: %f", &new_express->cost);
                    items_read++;
                } else if (strstr(line, "种类:") != NULL) {
                    sscanf(line, "种类: %d", &new_express->type);
                    items_read++;
                } else if (strstr(line, "位置:") != NULL) {
                    sscanf(line, "位置: %d", &new_express->receive);
                    items_read++;
                } else if (strstr(line, "学号:") != NULL) {
                    sscanf(line, "学号: %llu", &new_express->id);
                    items_read++;
                }
            }

            if (head == NULL) {
                head = new_express;
                tail = new_express;
            } else {
                tail->next = new_express;
                tail = new_express;
            }
        }
    }

    fclose(fp);
    printf("从 %s 加载了快递数据\n", filename);
    return head;
}

void backup_data() {
    print_header("数据备份");

    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char backup_name[100];

    sprintf(backup_name, "backup_%04d%02d%02d_%02d%02d%02d",
            tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
            tm->tm_hour, tm->tm_min, tm->tm_sec);

    create_directory("backup");

    char student_backup[150];
    char express_backup[150];

    sprintf(student_backup, "backup/%s_student.txt", backup_name);
    sprintf(express_backup, "backup/%s_express.txt", backup_name);

    save_students_to_file(student_head, student_backup);
    save_expresses_to_file(express_head, express_backup);

    printf("数据已备份到 backup/%s_*.txt\n", backup_name);
}

void restore_data() {
    print_header("数据恢复");

    printf("警告：恢复数据将覆盖当前内存中的数据！\n");
    printf("确定要恢复数据吗？(y/n): ");

    char confirm;
    scanf(" %c", &confirm);
    clear_input_buffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("已取消恢复操作。\n");
        return;
    }

    char filename[100];
    printf("请输入备份文件名前缀（不含_student.txt）: ");
    fgets(filename, 100, stdin);
    filename[strcspn(filename, "\n")] = 0;

    char student_file[150];
    char express_file[150];

    snprintf(student_file, sizeof(student_file), "backup/%s_student.txt", filename);
    snprintf(express_file, sizeof(express_file), "backup/%s_express.txt", filename);

    FILE *fp1 = fopen(student_file, "r");
    FILE *fp2 = fopen(express_file, "r");
    if (fp1 == NULL && fp2 == NULL) {
        printf("备份文件不存在！\n");
        return;
    }
    if (fp1) fclose(fp1);
    if (fp2) fclose(fp2);

    student *new_student_head = load_students_from_file(student_file);
    express *new_express_head = load_expresses_from_file(express_file);

    if (new_student_head == NULL && new_express_head == NULL) {
        printf("恢复失败，备份文件可能已损坏！\n");
        return;
    }

    student *current_student = student_head;
    while (current_student != NULL) {
        student *next = current_student->next;
        free(current_student);
        current_student = next;
    }

    express *current_express = express_head;
    while (current_express != NULL) {
        express *next = current_express->next;
        free(current_express);
        current_express = next;
    }

    student_head = new_student_head;
    express_head = new_express_head;

    printf("数据恢复成功！\n");

    save_students_to_file(student_head, "student.txt");
    save_expresses_to_file(express_head, "express.txt");
}

void display_file_menu() {
    int choice;

    do {
        print_header("数据文件操作");
        printf("1. 备份数据\n");
        printf("2. 恢复数据\n");
        printf("0. 返回主菜单\n");
        printf("请选择: ");

        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                backup_data();
                break;
            case 2:
                restore_data();
                break;
            case 0:
                return;
            default:
                printf("无效的选择！\n");
        }

        if (choice != 0) {
            press_any_key_to_continue();
    }
  } while (choice != 0);
}

int main() {
    init_system();

    print_header("学生快递收寄统计系统");
    printf("欢迎使用！\n");
    printf("========================================\n");

    student_head = load_students_from_file("student.txt");
    express_head = load_expresses_from_file("express.txt");

    printf("按任意键继续...\n");
    getchar();

    display_main_menu();
    cleanup_system();

    print_header("感谢使用学生快递收寄统计系统！");

    #ifdef _WIN32
        printf("按任意键退出...");
        getchar();
    #else
        printf("程序结束。\n");
    #endif

    return 0;
}
