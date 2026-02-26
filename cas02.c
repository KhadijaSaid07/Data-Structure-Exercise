#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_STR 64
#define MAX_MSG 256
#define MAX_CITIZENS 500
#define MAX_NOTIF 200

#define ROLE_OFFICE  0
#define ROLE_CITIZEN 1

#define PRIO_LOW       0
#define PRIO_NORMAL    1
#define PRIO_HIGH      2
#define PRIO_EMERGENCY 3

#define TGT_ALL       0
#define TGT_REGION    1
#define TGT_STATUS    2
#define TGT_EDUCATION 3

typedef struct {
    int id;
    char name[MAX_STR];
    char region[MAX_STR];
    int status;
    int education;
} Citizen;

typedef struct {
    int id;
    char title[MAX_STR];
    char message[MAX_MSG];
    char office[MAX_STR];
    int priority;
    int target_type;
    char target_value[MAX_STR];
    char created_at[MAX_STR];
    int active;
} Notification;

Citizen citizens[MAX_CITIZENS];
Notification notifications[MAX_NOTIF];
int citizen_count = 0;
int notif_count = 0;
int cid_counter = 100;
int nid_counter = 1;

void clear_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void get_time(char *buf) {
    time_t t = time(NULL);
    strftime(buf, MAX_STR, "%Y-%m-%d %H:%M", localtime(&t));
}

char* priority_text(int p) {
    if(p == 0) return "Low";
    if(p == 1) return "Normal";
    if(p == 2) return "High";
    if(p == 3) return "EMERGENCY";
    return "Unknown";
}

char* target_text(int t) {
    if(t == 0) return "Everyone";
    if(t == 1) return "Region";
    if(t == 2) return "Status";
    if(t == 3) return "Education";
    return "Unknown";
}

char* status_text(int s) {
    if(s == 0) return "Student";
    if(s == 1) return "Worker";
    if(s == 2) return "General";
    return "Unknown";
}

char* education_text(int e) {
    if(e == 0) return "Primary";
    if(e == 1) return "O-Level";
    if(e == 2) return "A-Level";
    if(e == 3) return "Diploma";
    if(e == 4) return "Undergrad";
    if(e == 5) return "Postgrad";
    return "Unknown";
}

void safe_input(char *buffer, int size) {
    fgets(buffer, size, stdin);
    int len = strlen(buffer);
    if(len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    }
}

int get_number(int min, int max) {
    int num;
    while(1) {
        if(scanf("%d", &num) != 1) {
            clear_stdin();
            printf("Please enter a number: ");
            continue;
        }
        clear_stdin();
        if(num >= min && num <= max) {
            return num;
        }
        printf("Enter between %d and %d: ", min, max);
    }
}

int is_valid_name(char *name) {
    if(strlen(name) < 2) return 0;
    if(strlen(name) > 30) return 0;
    
    for(int i = 0; name[i]; i++) {
        if(!isalpha(name[i]) && name[i] != ' ' && name[i] != '-') {
            return 0;
        }
    }
    return 1;
}

int is_valid_region(char *region) {
    if(strlen(region) < 2) return 0;
    if(strlen(region) > 30) return 0;
    return 1;
}

void save_data() {
    FILE *f = fopen("citizens.txt", "w");
    if(f) {
        fprintf(f, "%d\n", citizen_count);
        for(int i = 0; i < citizen_count; i++) {
            fprintf(f, "%d\n", citizens[i].id);
            fprintf(f, "%s\n", citizens[i].name);
            fprintf(f, "%s\n", citizens[i].region);
            fprintf(f, "%d\n", citizens[i].status);
            fprintf(f, "%d\n", citizens[i].education);
        }
        fclose(f);
    }
    
    f = fopen("notifications.txt", "w");
    if(f) {
        fprintf(f, "%d\n", notif_count);
        for(int i = 0; i < notif_count; i++) {
            fprintf(f, "%d\n", notifications[i].id);
            fprintf(f, "%s\n", notifications[i].title);
            fprintf(f, "%s\n", notifications[i].message);
            fprintf(f, "%s\n", notifications[i].office);
            fprintf(f, "%d\n", notifications[i].priority);
            fprintf(f, "%d\n", notifications[i].target_type);
            fprintf(f, "%s\n", notifications[i].target_value);
            fprintf(f, "%s\n", notifications[i].created_at);
            fprintf(f, "%d\n", notifications[i].active);
        }
        fclose(f);
    }
    
    printf("\n✅ Data saved successfully!\n");
}

void load_data() {
    FILE *f = fopen("citizens.txt", "r");
    if(f) {
        fscanf(f, "%d\n", &citizen_count);
        for(int i = 0; i < citizen_count; i++) {
            fscanf(f, "%d\n", &citizens[i].id);
            fgets(citizens[i].name, MAX_STR, f);
            citizens[i].name[strlen(citizens[i].name)-1] = '\0';
            fgets(citizens[i].region, MAX_STR, f);
            citizens[i].region[strlen(citizens[i].region)-1] = '\0';
            fscanf(f, "%d\n", &citizens[i].status);
            fscanf(f, "%d\n", &citizens[i].education);
        }
        fclose(f);
        if(citizen_count > 0) {
            cid_counter = citizens[citizen_count-1].id + 1;
        }
    }
    
    f = fopen("notifications.txt", "r");
    if(f) {
        fscanf(f, "%d\n", &notif_count);
        for(int i = 0; i < notif_count; i++) {
            fscanf(f, "%d\n", &notifications[i].id);
            fgets(notifications[i].title, MAX_STR, f);
            notifications[i].title[strlen(notifications[i].title)-1] = '\0';
            fgets(notifications[i].message, MAX_MSG, f);
            notifications[i].message[strlen(notifications[i].message)-1] = '\0';
            fgets(notifications[i].office, MAX_STR, f);
            notifications[i].office[strlen(notifications[i].office)-1] = '\0';
            fscanf(f, "%d\n", &notifications[i].priority);
            fscanf(f, "%d\n", &notifications[i].target_type);
            fgets(notifications[i].target_value, MAX_STR, f);
            notifications[i].target_value[strlen(notifications[i].target_value)-1] = '\0';
            fgets(notifications[i].created_at, MAX_STR, f);
            notifications[i].created_at[strlen(notifications[i].created_at)-1] = '\0';
            fscanf(f, "%d\n", &notifications[i].active);
        }
        fclose(f);
        if(notif_count > 0) {
            nid_counter = notifications[notif_count-1].id + 1;
        }
    }
}

int find_citizen_by_id(int id) {
    for(int i = 0; i < citizen_count; i++) {
        if(citizens[i].id == id) {
            return i;
        }
    }
    return -1;
}

int find_citizen_by_name(char *name) {
    for(int i = 0; i < citizen_count; i++) {
        if(strcmp(citizens[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int find_notification(int id) {
    for(int i = 0; i < notif_count; i++) {
        if(notifications[i].id == id) {
            return i;
        }
    }
    return -1;
}

void sort_notifications() {
    for(int i = 0; i < notif_count - 1; i++) {
        for(int j = 0; j < notif_count - i - 1; j++) {
            if(notifications[j].priority < notifications[j+1].priority) {
                Notification temp = notifications[j];
                notifications[j] = notifications[j+1];
                notifications[j+1] = temp;
            }
        }
    }
}

int citizen_matches(int citizen_index, int notif_index) {
    Citizen c = citizens[citizen_index];
    Notification n = notifications[notif_index];
    
    if(n.priority == PRIO_EMERGENCY) return 1;
    if(n.target_type == TGT_ALL) return 1;
    if(n.target_type == TGT_REGION) return strstr(c.region, n.target_value) != NULL;
    if(n.target_type == TGT_STATUS) return c.status == atoi(n.target_value);
    if(n.target_type == TGT_EDUCATION) return c.education >= atoi(n.target_value);
    
    return 0;
}

void show_statistics() {
    int active = 0;
    int emergency = 0;
    int students = 0, workers = 0, general = 0;
    
    for(int i = 0; i < notif_count; i++) {
        if(notifications[i].active) active++;
        if(notifications[i].priority == PRIO_EMERGENCY) emergency++;
    }
    
    for(int i = 0; i < citizen_count; i++) {
        if(citizens[i].status == 0) students++;
        else if(citizens[i].status == 1) workers++;
        else general++;
    }
    
    printf("\n📊 SYSTEM STATISTICS\n");
    printf("====================\n");
    printf("Total Citizens: %d\n", citizen_count);
    printf("  - Students: %d\n", students);
    printf("  - Workers: %d\n", workers);
    printf("  - General: %d\n", general);
    printf("Total Notifications: %d\n", notif_count);
    printf("Active Notifications: %d\n", active);
    printf("Emergency Alerts: %d\n", emergency);
}

int admin_login() {
    char password[MAX_STR];
    printf("Enter admin password: ");
    safe_input(password, MAX_STR);
    
    if(strcmp(password, "admin123") == 0) {
        printf("✅ Admin access granted.\n");
        return 1;
    }
    printf("❌ Wrong password!\n");
    return 0;
}

void register_citizen() {
    if(citizen_count >= MAX_CITIZENS) {
        printf("System is full. Cannot register more citizens.\n");
        return;
    }
    
    Citizen c;
    c.id = cid_counter++;
    
    do {
        printf("Enter your name: ");
        safe_input(c.name, MAX_STR);
        if(!is_valid_name(c.name)) {
            printf("Invalid name. Use only letters, spaces, and hyphens.\n");
        }
    } while(!is_valid_name(c.name));
    
    do {
        printf("Enter your region: ");
        safe_input(c.region, MAX_STR);
        if(!is_valid_region(c.region)) {
            printf("Region cannot be empty.\n");
        }
    } while(!is_valid_region(c.region));
    
    printf("Status (0=Student, 1=Worker, 2=General): ");
    c.status = get_number(0, 2);
    
    printf("Education (0=Primary, 1=O-Level, 2=A-Level, 3=Diploma, 4=Undergrad, 5=Postgrad): ");
    c.education = get_number(0, 5);
    
    citizens[citizen_count] = c;
    citizen_count++;
    save_data();
    
    printf("\n✅ Registration successful!\n");
    printf("Your Citizen ID is: %d\n", c.id);
}

void search_citizen() {
    if(citizen_count == 0) {
        printf("No citizens registered yet.\n");
        return;
    }
    
    printf("Search by:\n");
    printf("1. ID\n");
    printf("2. Name\n");
    printf("Choice: ");
    
    int choice = get_number(1, 2);
    int index = -1;
    
    if(choice == 1) {
        printf("Enter ID: ");
        int id = get_number(100, 9999);
        index = find_citizen_by_id(id);
    } else {
        printf("Enter name: ");
        char name[MAX_STR];
        safe_input(name, MAX_STR);
        index = find_citizen_by_name(name);
    }
    
    if(index == -1) {
        printf("Citizen not found.\n");
        return;
    }
    
    Citizen c = citizens[index];
    printf("\n📋 Citizen Information:\n");
    printf("ID: %d\n", c.id);
    printf("Name: %s\n", c.name);
    printf("Region: %s\n", c.region);
    printf("Status: %s\n", status_text(c.status));
    printf("Education: %s\n", education_text(c.education));
}

void list_all_citizens() {
    if(citizen_count == 0) {
        printf("No citizens registered.\n");
        return;
    }
    
    printf("\n📋 ALL REGISTERED CITIZENS\n");
    printf("ID    Name                      Region           Status     Education\n");
    printf("----------------------------------------------------------------------\n");
    
    for(int i = 0; i < citizen_count; i++) {
        printf("%-5d %-24s %-15s %-10s %-10s\n",
               citizens[i].id,
               citizens[i].name,
               citizens[i].region,
               status_text(citizens[i].status),
               education_text(citizens[i].education));
    }
}

int citizen_login() {
    if(citizen_count == 0) {
        printf("No citizens registered. Please register first.\n");
        return -1;
    }
    
    printf("Enter your Citizen ID: ");
    int id = get_number(100, 9999);
    
    int index = find_citizen_by_id(id);
    if(index == -1) {
        printf("Citizen ID not found!\n");
        return -1;
    }
    
    printf("Welcome, %s!\n", citizens[index].name);
    return index;
}

void create_notification() {
    if(notif_count >= MAX_NOTIF) {
        printf("Notification system is full.\n");
        return;
    }
    
    Notification n;
    n.id = nid_counter++;
    n.active = 1;
    get_time(n.created_at);
    
    printf("Office name: ");
    safe_input(n.office, MAX_STR);
    
    printf("Title: ");
    safe_input(n.title, MAX_STR);
    
    printf("Message: ");
    safe_input(n.message, MAX_MSG);
    
    printf("Priority (0=Low, 1=Normal, 2=High, 3=Emergency): ");
    n.priority = get_number(0, 3);
    
    printf("Target (0=Everyone, 1=Region, 2=Status, 3=Education): ");
    n.target_type = get_number(0, 3);
    
    if(n.target_type == TGT_REGION) {
        printf("Region name: ");
        safe_input(n.target_value, MAX_STR);
    }
    else if(n.target_type == TGT_STATUS) {
        printf("Status (0=Student, 1=Worker, 2=General): ");
        int v = get_number(0, 2);
        sprintf(n.target_value, "%d", v);
    }
    else if(n.target_type == TGT_EDUCATION) {
        printf("Minimum education level (0-5): ");
        int v = get_number(0, 5);
        sprintf(n.target_value, "%d", v);
    }
    else {
        strcpy(n.target_value, "all");
    }
    
    notifications[notif_count] = n;
    notif_count++;
    save_data();
    
    printf("\n✅ Notification created!\n");
    printf("Notification ID: %d\n", n.id);
}

void list_notifications() {
    if(notif_count == 0) {
        printf("No notifications.\n");
        return;
    }
    
    sort_notifications();
    
    printf("\n📢 ACTIVE NOTIFICATIONS\n");
    printf("ID    Title                    Office           Priority   Target\n");
    printf("------------------------------------------------------------------\n");
    
    for(int i = 0; i < notif_count; i++) {
        if(notifications[i].active) {
            printf("%-5d %-23s %-16s %-10s %-8s\n",
                   notifications[i].id,
                   notifications[i].title,
                   notifications[i].office,
                   priority_text(notifications[i].priority),
                   target_text(notifications[i].target_type));
        }
    }
}

void search_notification() {
    if(notif_count == 0) {
        printf("No notifications.\n");
        return;
    }
    
    printf("Enter notification ID: ");
    int id = get_number(1, 9999);
    
    int index = find_notification(id);
    if(index == -1) {
        printf("Notification not found.\n");
        return;
    }
    
    Notification n = notifications[index];
    printf("\n📌 Notification Details:\n");
    printf("ID: %d\n", n.id);
    printf("Title: %s\n", n.title);
    printf("Office: %s\n", n.office);
    printf("Priority: %s\n", priority_text(n.priority));
    printf("Target: %s\n", target_text(n.target_type));
    
    if(n.target_type == TGT_REGION) {
        printf("Region: %s\n", n.target_value);
    }
    else if(n.target_type == TGT_STATUS) {
        printf("Status: %s\n", status_text(atoi(n.target_value)));
    }
    else if(n.target_type == TGT_EDUCATION) {
        printf("Min Education: %s\n", education_text(atoi(n.target_value)));
    }
    
    printf("Message: %s\n", n.message);
    printf("Created: %s\n", n.created_at);
    printf("Status: %s\n", n.active ? "Active" : "Inactive");
}

void remove_notification() {
    if(notif_count == 0) {
        printf("No notifications.\n");
        return;
    }
    
    printf("Enter notification ID to remove: ");
    int id = get_number(1, 9999);
    
    int index = find_notification(id);
    if(index == -1) {
        printf("Notification not found.\n");
        return;
    }
    
    printf("Are you sure? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clear_stdin();
    
    if(confirm == 'y' || confirm == 'Y') {
        notifications[index].active = 0;
        save_data();
        printf("✅ Notification %d has been removed.\n", id);
    } else {
        printf("Removal cancelled.\n");
    }
}

void view_citizen_alerts(int citizen_index) {
    if(citizen_index == -1) return;
    
    sort_notifications();
    
    printf("\n🔔 ALERTS FOR %s\n", citizens[citizen_index].name);
    printf("====================================\n");
    
    int found = 0;
    
    for(int i = 0; i < notif_count; i++) {
        if(notifications[i].active && citizen_matches(citizen_index, i)) {
            printf("\n[%s] %s\n", 
                   priority_text(notifications[i].priority),
                   notifications[i].title);
            printf("From: %s\n", notifications[i].office);
            printf("Date: %s\n", notifications[i].created_at);
            printf("Message: %s\n", notifications[i].message);
            printf("------------------------------------\n");
            found++;
        }
    }
    
    if(!found) {
        printf("No alerts for you at this time.\n");
    }
}

void admin_menu() {
    int choice;
    
    do {
        printf("\n╔══════════════════════════════════╗\n");
        printf("║      OFFICE ADMIN MENU           ║\n");
        printf("╠══════════════════════════════════╣\n");
        printf("║ 1. Create Notification           ║\n");
        printf("║ 2. List Notifications            ║\n");
        printf("║ 3. Search Notification           ║\n");
        printf("║ 4. Remove Notification           ║\n");
        printf("║ 5. List All Citizens             ║\n");
        printf("║ 6. View Statistics               ║\n");
        printf("║ 7. Save Data                     ║\n");
        printf("║ 0. Logout                        ║\n");
        printf("╚══════════════════════════════════╝\n");
        printf("Choice: ");
        
        choice = get_number(0, 7);
        
        switch(choice) {
            case 1: create_notification(); break;
            case 2: list_notifications(); break;
            case 3: search_notification(); break;
            case 4: remove_notification(); break;
            case 5: list_all_citizens(); break;
            case 6: show_statistics(); break;
            case 7: save_data(); break;
            case 0: printf("Logging out...\n"); break;
        }
    } while(choice != 0);
}

void citizen_menu() {
    int choice;
    int logged_in = -1;
    
    do {
        printf("\n╔══════════════════════════════════╗\n");
        printf("║       CITIZEN PORTAL             ║\n");
        printf("╠══════════════════════════════════╣\n");
        
        if(logged_in != -1) {
            printf("║ Logged in: %-20s║\n", citizens[logged_in].name);
        }
        
        printf("║ 1. Register                     ║\n");
        printf("║ 2. Login                        ║\n");
        printf("║ 3. Search Citizen               ║\n");
        printf("║ 4. View My Alerts               ║\n");
        printf("║ 5. Logout                       ║\n");
        printf("║ 0. Exit                         ║\n");
        printf("╚══════════════════════════════════╝\n");
        printf("Choice: ");
        
        choice = get_number(0, 5);
        
        switch(choice) {
            case 1:
                register_citizen();
                break;
                
            case 2:
                logged_in = citizen_login();
                break;
                
            case 3:
                search_citizen();
                break;
                
            case 4:
                if(logged_in != -1) {
                    view_citizen_alerts(logged_in);
                } else {
                    printf("Please login first.\n");
                }
                break;
                
            case 5:
                if(logged_in != -1) {
                    logged_in = -1;
                    printf("Logged out successfully.\n");
                } else {
                    printf("Not logged in.\n");
                }
                break;
                
            case 0:
                printf("Goodbye!\n");
                break;
        }
    } while(choice != 0);
}

int main() {
    load_data();
    
    printf("\n");
    printf("╔════════════════════════════════════╗\n");
    printf("║    CITIZEN ALERT SYSTEM v5.0       ║\n");
    printf("║         Zanzibar                   ║\n");
    printf("╚════════════════════════════════════╝\n");
    
    int role;
    
    while(1) {
        printf("\n      Select your role:\n");
        printf("            0. Office Admin\n");
        printf("            1. Citizen\n");
        printf("           -1. Exit System\n");
        printf("Choice: ");
        
        role = get_number(-1, 1);
        
        if(role == -1) {
            save_data();
            break;
        }
        
        if(role == ROLE_OFFICE) {
            if(admin_login()) {
                admin_menu();
            }
        }
        else if(role == ROLE_CITIZEN) {
            citizen_menu();
        }
    }
    
    printf("\nThank you for using Citizen Alert System!\n");
    printf("Goodbye!\n");
    
    return 0;
}
