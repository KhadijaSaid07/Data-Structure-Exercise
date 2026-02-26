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
    struct tm *tm = localtime(&t);
    sprintf(buf, "%02d-%02d-%d %02d:%02d", 
            tm->tm_mday, tm->tm_mon+1, tm->tm_year+1900,
            tm->tm_hour, tm->tm_min);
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
    for(int i = 0; name[i]; i++) {
        if(!isalpha(name[i]) && name[i] != ' ') {
            return 0;
        }
    }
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
    printf("\nData saved successfully!\n");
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
    
    if(!n.active) return 0;
    if(n.priority == PRIO_EMERGENCY) return 1;
    if(n.target_type == TGT_ALL) return 1;
    if(n.target_type == TGT_REGION && strstr(c.region, n.target_value)) return 1;
    if(n.target_type == TGT_STATUS && c.status == atoi(n.target_value)) return 1;
    if(n.target_type == TGT_EDUCATION && c.education >= atoi(n.target_value)) return 1;
    return 0;
}

void show_statistics() {
    int active = 0, emergency = 0;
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
    
    printf("\n=== SYSTEM STATISTICS ===\n");
    printf("Total Citizens: %d\n", citizen_count);
    printf("- Students: %d\n", students);
    printf("- Workers: %d\n", workers);
    printf("- General: %d\n", general);
    printf("Total Notifications: %d\n", notif_count);
    printf("Active Notifications: %d\n", active);
    printf("Emergency Alerts: %d\n", emergency);
}

int admin_login() {
    char password[MAX_STR];
    printf("Enter admin password: ");
    safe_input(password, MAX_STR);
    
    if(strcmp(password, "admin123") == 0) {
        printf("Access granted.\n");
        return 1;
    }
    printf("Wrong password!\n");
    return 0;
}

void register_citizen() {
    if(citizen_count >= MAX_CITIZENS) {
        printf("System is full.\n");
        return;
    }
    
    Citizen c;
    c.id = cid_counter++;
    
    do {
        printf("Enter your name: ");
        safe_input(c.name, MAX_STR);
        if(!is_valid_name(c.name)) {
            printf("Invalid name. Use only letters and spaces.\n");
        }
    } while(!is_valid_name(c.name));
    
    printf("Enter your region: ");
    safe_input(c.region, MAX_STR);
    
    printf("Status (0=Student, 1=Worker, 2=General): ");
    c.status = get_number(0, 2);
    
    printf("Education (0-5): ");
    c.education = get_number(0, 5);
    
    citizens[citizen_count] = c;
    citizen_count++;
    save_data();
    
    printf("\nRegistration successful!\n");
    printf("Your Citizen ID is: %d\n", c.id);
}

int citizen_login() {
    if(citizen_count == 0) {
        printf("No citizens registered.\n");
        return -1;
    }
    
    printf("Enter your Citizen ID: ");
    int id = get_number(100, 9999);
    
    int index = find_citizen_by_id(id);
    if(index == -1) {
        printf("ID not found!\n");
        return -1;
    }
    
    printf("Welcome, %s!\n", citizens[index].name);
    return index;
}

void create_notification() {
    if(notif_count >= MAX_NOTIF) {
        printf("System is full.\n");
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
    
    printf("Target (0=All, 1=Region, 2=Status, 3=Education): ");
    n.target_type = get_number(0, 3);
    
    if(n.target_type == TGT_REGION) {
        printf("Region name: ");
        safe_input(n.target_value, MAX_STR);
    }
    else if(n.target_type == TGT_STATUS) {
        printf("Status (0-2): ");
        int v = get_number(0, 2);
        sprintf(n.target_value, "%d", v);
    }
    else if(n.target_type == TGT_EDUCATION) {
        printf("Minimum education (0-5): ");
        int v = get_number(0, 5);
        sprintf(n.target_value, "%d", v);
    }
    else {
        strcpy(n.target_value, "all");
    }
    
    notifications[notif_count] = n;
    notif_count++;
    save_data();
    
    printf("\nNotification created! ID: %d\n", n.id);
}

void list_notifications() {
    if(notif_count == 0) {
        printf("No notifications.\n");
        return;
    }
    
    sort_notifications();
    
    printf("\nACTIVE NOTIFICATIONS:\n");
    printf("ID   Title                Office        Priority  Target\n");
    printf("--------------------------------------------------------\n");
    
    for(int i = 0; i < notif_count; i++) {
        if(notifications[i].active) {
            printf("%-4d %-19s %-13s %-9s %s\n",
                   notifications[i].id,
                   notifications[i].title,
                   notifications[i].office,
                   priority_text(notifications[i].priority),
                   target_text(notifications[i].target_type));
        }
    }
}

void search_notification() {
    printf("Enter notification ID: ");
    int id = get_number(1, 9999);
    
    int index = find_notification(id);
    if(index == -1) {
        printf("Not found.\n");
        return;
    }
    
    Notification n = notifications[index];
    printf("\nID: %d\n", n.id);
    printf("Title: %s\n", n.title);
    printf("Office: %s\n", n.office);
    printf("Priority: %s\n", priority_text(n.priority));
    printf("Target: %s\n", target_text(n.target_type));
    printf("Message: %s\n", n.message);
    printf("Created: %s\n", n.created_at);
    printf("Status: %s\n", n.active ? "Active" : "Inactive");
}

void remove_notification() {
    printf("Enter notification ID to remove: ");
    int id = get_number(1, 9999);
    
    int index = find_notification(id);
    if(index == -1) {
        printf("Not found.\n");
        return;
    }
    
    printf("Are you sure? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clear_stdin();
    
    if(confirm == 'y' || confirm == 'Y') {
        notifications[index].active = 0;
        save_data();
        printf("Notification removed.\n");
    }
}

void view_citizen_alerts(int citizen_index) {
    if(citizen_index == -1) return;
    
    sort_notifications();
    
    printf("\nALERTS FOR %s:\n", citizens[citizen_index].name);
    printf("========================\n");
    
    int found = 0;
    
    for(int i = 0; i < notif_count; i++) {
        if(citizen_matches(citizen_index, i)) {
            printf("\n[%s] %s\n", 
                   priority_text(notifications[i].priority),
                   notifications[i].title);
            printf("From: %s\n", notifications[i].office);
            printf("Date: %s\n", notifications[i].created_at);
            printf("Message: %s\n", notifications[i].message);
            found++;
        }
    }
    
    if(!found) {
        printf("No alerts for you.\n");
    }
}

void admin_menu() {
    int choice;
    
    do {
        printf("\n=== ADMIN MENU ===\n");
        printf("1. Create Notification\n");
        printf("2. List Notifications\n");
        printf("3. Search Notification\n");
        printf("4. Remove Notification\n");
        printf("5. List All Citizens\n");
        printf("6. View Statistics\n");
        printf("7. Save Data\n");
        printf("0. Logout\n");
        printf("Choice: ");
        
        choice = get_number(0, 7);
        
        switch(choice) {
            case 1: create_notification(); break;
            case 2: list_notifications(); break;
            case 3: search_notification(); break;
            case 4: remove_notification(); break;
            case 5: 
                for(int i = 0; i < citizen_count; i++) {
                    printf("ID: %d | Name: %s | Region: %s\n", 
                           citizens[i].id, citizens[i].name, citizens[i].region);
                }
                break;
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
        printf("\n=== CITIZEN MENU ===\n");
        if(logged_in != -1) {
            printf("Logged in: %s\n", citizens[logged_in].name);
        }
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Search Citizen\n");
        printf("4. View My Alerts\n");
        printf("5. Logout\n");
        printf("0. Exit\n");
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
                if(citizen_count > 0) {
                    printf("Enter ID to search: ");
                    int id = get_number(100, 9999);
                    int idx = find_citizen_by_id(id);
                    if(idx != -1) {
                        printf("Name: %s, Region: %s, Status: %s\n",
                               citizens[idx].name, citizens[idx].region,
                               status_text(citizens[idx].status));
                    } else {
                        printf("Not found.\n");
                    }
                }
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
                    printf("Logged out.\n");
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
    
    printf("\n=== CITIZEN ALERT SYSTEM ===\n");
    printf("         Zanzibar\n\n");
    
    int role;
    
    while(1) {
        printf("\nSelect role:\n");
        printf("0. Admin\n");
        printf("1. Citizen\n");
        printf("-1. Exit\n");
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
    
    printf("\nThank you for using the system..!\n");
    return 0;
}

