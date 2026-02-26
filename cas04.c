#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_STR 64
#define MAX_MSG 256

#define ROLE_OFFICE  0
#define ROLE_CITIZEN 1

#define OFFICE_ROLE_SUPER  0
#define OFFICE_ROLE_ADMIN  1

#define PRIO_LOW       0
#define PRIO_NORMAL    1
#define PRIO_HIGH      2
#define PRIO_EMERGENCY 3

#define TGT_ALL       0
#define TGT_REGION    1
#define TGT_STATUS    2
#define TGT_EDUCATION 3

#define MAX_ATTEMPTS 3

typedef struct OfficeAccount {
    int  id;
    char username[MAX_STR];
    char password[MAX_STR];
    char office_name[MAX_STR];
    int  role;
    int  active;
    struct OfficeAccount *next;
} OfficeAccount;

typedef struct Citizen {
    int  id;
    char name[MAX_STR];
    char region[MAX_STR];
    int  status;
    int  education;
    struct Citizen *next;
} Citizen;

typedef struct NotifNode {
    int  id;
    char title[MAX_STR];
    char message[MAX_MSG];
    char office[MAX_STR];
    int  priority;
    int  target_type;
    char target_value[MAX_STR];
    char created_at[MAX_STR];
    int  active;
    struct NotifNode *next;
} NotifNode;

typedef struct {
    NotifNode *front;
    NotifNode *rear;
    int size;
} Queue;

static OfficeAccount *office_list  = NULL;
static Citizen       *citizen_list = NULL;
static Queue          notif_queue  = {NULL, NULL, 0};

static int oid_counter = 1;
static int cid_counter = 100;
static int nid_counter = 1;

static const char *prio_str(int p) {
    const char *t[] = {"Low","Normal","High","EMERGENCY"};
    return (p>=0&&p<=3) ? t[p] : "?";
}

static const char *tgt_str(int t) {
    const char *s[] = {"All","Region","Status","Education"};
    return (t>=0&&t<=3) ? s[t] : "?";
}

static const char *status_str(int s) {
    const char *t[] = {"Student","Worker","General"};
    return (s>=0&&s<=2) ? t[s] : "?";
}

static const char *edu_str(int e) {
    const char *t[] = {"Primary","O-Level","A-Level","Diploma","Undergrad","Postgrad"};
    return (e>=0&&e<=5) ? t[e] : "?";
}

static const char *office_role_str(int r) {
    return r == OFFICE_ROLE_SUPER ? "Super Admin" : "Admin";
}

static void clear_stdin(void) {
    int c; while ((c=getchar())!='\n'&&c!=EOF);
}

static void get_time(char *buf, int len) {
    time_t t = time(NULL);
    strftime(buf, len, "%Y-%m-%d %H:%M", localtime(&t));
}

static int is_valid_username(char *name) {
    if(strlen(name) < 3) return 0;
    if(strlen(name) > 30) return 0;
    for(int i = 0; name[i]; i++) {
        if(!isalnum(name[i]) && name[i] != '_' && name[i] != '-') {
            return 0;
        }
    }
    return 1;
}

static int is_strong_password(char *pass) {
    if(strlen(pass) < 6) return 0;
    int has_upper = 0, has_lower = 0, has_digit = 0;
    for(int i = 0; pass[i]; i++) {
        if(isupper(pass[i])) has_upper = 1;
        if(islower(pass[i])) has_lower = 1;
        if(isdigit(pass[i])) has_digit = 1;
    }
    return has_upper && has_lower && has_digit;
}

static int is_valid_name(char *name) {
    if(strlen(name) < 2) return 0;
    if(strlen(name) > 30) return 0;
    for(int i = 0; name[i]; i++) {
        if(!isalpha(name[i]) && name[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

static void enqueue(NotifNode n) {
    NotifNode *node = malloc(sizeof(NotifNode));
    if (!node) { printf("Memory error!\n"); return; }
    *node = n;
    node->next = NULL;
    if (notif_queue.rear == NULL)
        notif_queue.front = notif_queue.rear = node;
    else {
        notif_queue.rear->next = node;
        notif_queue.rear = node;
    }
    notif_queue.size++;
}

static void sort_by_priority(void) {
    if (notif_queue.size <= 1) return;
    int swapped;
    do {
        swapped = 0;
        NotifNode *cur = notif_queue.front;
        while (cur && cur->next) {
            NotifNode *nxt = cur->next;
            if (cur->priority < nxt->priority) {
                NotifNode *an = cur->next, *bn = nxt->next;
                NotifNode tmp = *cur;
                *cur = *nxt; *nxt = tmp;
                cur->next = an; nxt->next = bn;
                swapped = 1;
            }
            cur = cur->next;
        }
    } while (swapped);
}

static OfficeAccount *find_office_by_id(int id) {
    OfficeAccount *a = office_list;
    while (a) { if (a->id==id) return a; a=a->next; }
    return NULL;
}

static OfficeAccount *find_office_by_username(const char *uname) {
    OfficeAccount *a = office_list;
    while (a) { if (strcmp(a->username, uname)==0) return a; a=a->next; }
    return NULL;
}

static Citizen *find_by_id(int id) {
    Citizen *c = citizen_list;
    while (c) { if (c->id==id) return c; c=c->next; }
    return NULL;
}

static Citizen *find_by_name(const char *name) {
    Citizen *c = citizen_list;
    while (c) { if (strcmp(c->name, name)==0) return c; c=c->next; }
    return NULL;
}

static NotifNode *find_notif(int id) {
    NotifNode *n = notif_queue.front;
    while (n) { if (n->id==id) return n; n=n->next; }
    return NULL;
}

static void save_all_data(void) {
    FILE *f = fopen("offices.txt", "w");
    if(f) {
        OfficeAccount *a = office_list;
        while(a) {
            fprintf(f, "%d\n", a->id);
            fprintf(f, "%s\n", a->username);
            fprintf(f, "%s\n", a->password);
            fprintf(f, "%s\n", a->office_name);
            fprintf(f, "%d\n", a->role);
            fprintf(f, "%d\n", a->active);
            a = a->next;
        }
        fclose(f);
    }
    
    f = fopen("citizens.txt", "w");
    if(f) {
        Citizen *c = citizen_list;
        while(c) {
            fprintf(f, "%d\n", c->id);
            fprintf(f, "%s\n", c->name);
            fprintf(f, "%s\n", c->region);
            fprintf(f, "%d\n", c->status);
            fprintf(f, "%d\n", c->education);
            c = c->next;
        }
        fclose(f);
    }
    
    f = fopen("notifications.txt", "w");
    if(f) {
        NotifNode *n = notif_queue.front;
        while(n) {
            fprintf(f, "%d\n", n->id);
            fprintf(f, "%s\n", n->title);
            fprintf(f, "%s\n", n->message);
            fprintf(f, "%s\n", n->office);
            fprintf(f, "%d\n", n->priority);
            fprintf(f, "%d\n", n->target_type);
            fprintf(f, "%s\n", n->target_value);
            fprintf(f, "%s\n", n->created_at);
            fprintf(f, "%d\n", n->active);
            n = n->next;
        }
        fclose(f);
    }
    printf("\n✅ All data saved successfully!\n");
}

static void load_all_data(void) {
    FILE *f = fopen("offices.txt", "r");
    if(f) {
        while(!feof(f)) {
            OfficeAccount *a = malloc(sizeof(OfficeAccount));
            if(fscanf(f, "%d\n", &a->id) != 1) { free(a); break; }
            fgets(a->username, MAX_STR, f); a->username[strlen(a->username)-1] = '\0';
            fgets(a->password, MAX_STR, f); a->password[strlen(a->password)-1] = '\0';
            fgets(a->office_name, MAX_STR, f); a->office_name[strlen(a->office_name)-1] = '\0';
            fscanf(f, "%d\n", &a->role);
            fscanf(f, "%d\n", &a->active);
            a->next = office_list;
            office_list = a;
            if(a->id >= oid_counter) oid_counter = a->id + 1;
        }
        fclose(f);
    }
    
    f = fopen("citizens.txt", "r");
    if(f) {
        while(!feof(f)) {
            Citizen *c = malloc(sizeof(Citizen));
            if(fscanf(f, "%d\n", &c->id) != 1) { free(c); break; }
            fgets(c->name, MAX_STR, f); c->name[strlen(c->name)-1] = '\0';
            fgets(c->region, MAX_STR, f); c->region[strlen(c->region)-1] = '\0';
            fscanf(f, "%d\n", &c->status);
            fscanf(f, "%d\n", &c->education);
            c->next = citizen_list;
            citizen_list = c;
            if(c->id >= cid_counter) cid_counter = c->id + 1;
        }
        fclose(f);
    }
    
    f = fopen("notifications.txt", "r");
    if(f) {
        while(!feof(f)) {
            NotifNode *n = malloc(sizeof(NotifNode));
            if(fscanf(f, "%d\n", &n->id) != 1) { free(n); break; }
            fgets(n->title, MAX_STR, f); n->title[strlen(n->title)-1] = '\0';
            fgets(n->message, MAX_MSG, f); n->message[strlen(n->message)-1] = '\0';
            fgets(n->office, MAX_STR, f); n->office[strlen(n->office)-1] = '\0';
            fscanf(f, "%d\n", &n->priority);
            fscanf(f, "%d\n", &n->target_type);
            fgets(n->target_value, MAX_STR, f); n->target_value[strlen(n->target_value)-1] = '\0';
            fgets(n->created_at, MAX_STR, f); n->created_at[strlen(n->created_at)-1] = '\0';
            fscanf(f, "%d\n", &n->active);
            n->next = NULL;
            if(notif_queue.rear == NULL) {
                notif_queue.front = notif_queue.rear = n;
            } else {
                notif_queue.rear->next = n;
                notif_queue.rear = n;
            }
            notif_queue.size++;
            if(n->id >= nid_counter) nid_counter = n->id + 1;
        }
        fclose(f);
    }
}

static void check_expired_notifications(void) {
    time_t now = time(NULL);
    NotifNode *n = notif_queue.front;
    while(n) {
        if(n->active) {
            struct tm tm_create = {0};
            sscanf(n->created_at, "%d-%d-%d", &tm_create.tm_year, &tm_create.tm_mon, &tm_create.tm_mday);
            tm_create.tm_year -= 1900;
            tm_create.tm_mon -= 1;
            time_t create_time = mktime(&tm_create);
            double days = difftime(now, create_time) / (60 * 60 * 24);
            if(days > 30) n->active = 0;
        }
        n = n->next;
    }
}

static void log_activity(const char *username, const char *action) {
    FILE *f = fopen("activity.log", "a");
    if(f) {
        char time_str[MAX_STR];
        get_time(time_str, MAX_STR);
        fprintf(f, "[%s] %s: %s\n", time_str, username, action);
        fclose(f);
    }
}

static OfficeAccount *office_login(void) {
    char uname[MAX_STR], pass[MAX_STR];
    int attempts = 0;

    if (office_list == NULL) {
        printf("\n  No office accounts exist yet.\n");
        printf("  The first account will be created as Super Admin.\n\n");

        OfficeAccount *acc = malloc(sizeof(OfficeAccount));
        if (!acc) { printf("  Memory error.\n"); return NULL; }
        memset(acc, 0, sizeof(OfficeAccount));
        acc->id   = oid_counter++;
        acc->role = OFFICE_ROLE_SUPER;
        acc->active = 1;

        do {
            printf("  Set Username (3-30 chars, letters, numbers, _ -): ");
            fgets(acc->username, MAX_STR, stdin);
            acc->username[strcspn(acc->username,"\n")] = 0;
            if(!is_valid_username(acc->username)) {
                printf("  Invalid username format.\n");
            }
        } while(!is_valid_username(acc->username));

        if (find_office_by_username(acc->username)) {
            free(acc);
            printf("  Username already taken.\n");
            return NULL;
        }

        do {
            printf("  Set Password (min 6 chars, upper, lower, number): ");
            fgets(acc->password, MAX_STR, stdin);
            acc->password[strcspn(acc->password,"\n")] = 0;
            if(!is_strong_password(acc->password)) {
                printf("  Password too weak.\n");
            }
        } while(!is_strong_password(acc->password));

        printf("  Office Name: ");
        fgets(acc->office_name, MAX_STR, stdin);
        acc->office_name[strcspn(acc->office_name,"\n")] = 0;

        acc->next   = office_list;
        office_list = acc;
        save_all_data();
        printf("\n  ✅ Super Admin account created! ID = %d\n", acc->id);
        printf("  Please log in.\n\n");
    }

    while(attempts < MAX_ATTEMPTS) {
        printf("\n  Attempt %d of %d\n", attempts+1, MAX_ATTEMPTS);
        printf("  Username: ");
        fgets(uname, MAX_STR, stdin);
        uname[strcspn(uname,"\n")] = 0;
        
        printf("  Password: ");
        fgets(pass, MAX_STR, stdin);
        pass[strcspn(pass,"\n")] = 0;

        OfficeAccount *acc = find_office_by_username(uname);
        if(acc && acc->active && strcmp(acc->password, pass) == 0) {
            printf("\n  ✅ Welcome, %s! [%s | %s]\n", acc->username,
                   acc->office_name, office_role_str(acc->role));
            log_activity(acc->username, "Logged in");
            return acc;
        }
        
        attempts++;
        printf("  Login failed. %d attempts remaining.\n", MAX_ATTEMPTS - attempts);
    }
    
    printf("  Too many failed attempts.\n");
    return NULL;
}

static void sa_create_account(void) {
    OfficeAccount *acc = malloc(sizeof(OfficeAccount));
    if (!acc) { printf("  Memory error.\n"); return; }
    memset(acc, 0, sizeof(OfficeAccount));
    acc->id     = oid_counter++;
    acc->active = 1;

    do {
        printf("  Username (3-30 chars, letters, numbers, _ -): ");
        fgets(acc->username, MAX_STR, stdin);
        acc->username[strcspn(acc->username,"\n")] = 0;
        if(!is_valid_username(acc->username)) {
            printf("  Invalid username format.\n");
        }
    } while(!is_valid_username(acc->username));

    if (find_office_by_username(acc->username)) {
        free(acc);
        printf("  Username already exists.\n");
        return;
    }

    do {
        printf("  Password (min 6 chars, upper, lower, number): ");
        fgets(acc->password, MAX_STR, stdin);
        acc->password[strcspn(acc->password,"\n")] = 0;
        if(!is_strong_password(acc->password)) {
            printf("  Password too weak.\n");
        }
    } while(!is_strong_password(acc->password));

    printf("  Office Name: ");
    fgets(acc->office_name, MAX_STR, stdin);
    acc->office_name[strcspn(acc->office_name,"\n")] = 0;

    printf("  Role [0=Admin 1=Super Admin]: ");
    int r; scanf("%d",&r); clear_stdin();
    acc->role = (r==1) ? OFFICE_ROLE_SUPER : OFFICE_ROLE_ADMIN;

    acc->next   = office_list;
    office_list = acc;
    save_all_data();
    printf("  ✅ Account created. ID = %d\n", acc->id);
    log_activity("System", "Created new account");
}

static void sa_list_accounts(void) {
    printf("\n  %-4s %-20s %-20s %-14s %-8s\n","ID","Username","Office","Role","Active");
    printf("  ---------------------------------------------------------------------\n");
    OfficeAccount *a = office_list;
    while (a) {
        printf("  %-4d %-20s %-20s %-14s %-8s\n",
               a->id, a->username, a->office_name,
               office_role_str(a->role), a->active ? "Yes" : "No");
        a = a->next;
    }
}

static void sa_toggle_account(void) {
    printf("  Enter Account ID to toggle: ");
    int id; scanf("%d",&id); clear_stdin();
    OfficeAccount *a = find_office_by_id(id);
    if (!a) { printf("  Account not found.\n"); return; }
    a->active = !a->active;
    save_all_data();
    printf("  ✅ Account %d is now %s.\n", a->id, a->active ? "Active" : "Inactive");
    log_activity("System", "Toggled account status");
}

static void sa_delete_account(OfficeAccount *current) {
    printf("  Enter Account ID to delete: ");
    int id; scanf("%d",&id); clear_stdin();
    if (id == current->id) { printf("  Cannot delete your own account.\n"); return; }

    OfficeAccount *prev = NULL, *a = office_list;
    while (a && a->id != id) { prev = a; a = a->next; }
    if (!a) { printf("  Account not found.\n"); return; }

    if (prev) prev->next = a->next;
    else       office_list = a->next;
    save_all_data();
    printf("  ✅ Account %d deleted.\n", a->id);
    free(a);
    log_activity("System", "Deleted account");
}

static void sa_reset_password(void) {
    printf("  Enter Account ID: ");
    int id; scanf("%d",&id); clear_stdin();
    OfficeAccount *a = find_office_by_id(id);
    if (!a) { printf("  Account not found.\n"); return; }

    char np[MAX_STR];
    do {
        printf("  New Password (min 6 chars, upper, lower, number): ");
        fgets(np, MAX_STR, stdin);
        np[strcspn(np,"\n")] = 0;
        if(!is_strong_password(np)) {
            printf("  Password too weak.\n");
        }
    } while(!is_strong_password(np));
    
    strcpy(a->password, np);
    save_all_data();
    printf("  ✅ Password updated for %s.\n", a->username);
    log_activity("System", "Reset password");
}

static void notif_create(OfficeAccount *acc) {
    NotifNode n;
    memset(&n, 0, sizeof(n));
    n.id = nid_counter++;
    n.active = 1;
    get_time(n.created_at, MAX_STR);
    strcpy(n.office, acc->office_name);

    printf("  Title: ");
    fgets(n.title, MAX_STR, stdin);
    n.title[strcspn(n.title,"\n")] = 0;

    printf("  Message: ");
    fgets(n.message, MAX_MSG, stdin);
    n.message[strcspn(n.message,"\n")] = 0;

    printf("  Priority [0=Low 1=Normal 2=High 3=Emergency]: ");
    scanf("%d",&n.priority); clear_stdin();

    printf("  Target [0=All 1=Region 2=Status 3=Education]: ");
    scanf("%d",&n.target_type); clear_stdin();

    if (n.target_type == TGT_REGION) {
        printf("  Region name: ");
        fgets(n.target_value, MAX_STR, stdin);
        n.target_value[strcspn(n.target_value,"\n")] = 0;
    } else if (n.target_type == TGT_STATUS) {
        printf("  Status [0=Student 1=Worker 2=General]: ");
        int v; scanf("%d",&v); clear_stdin();
        snprintf(n.target_value, MAX_STR, "%d", v);
    } else if (n.target_type == TGT_EDUCATION) {
        printf("  Min Education level [0-5]: ");
        int v; scanf("%d",&v); clear_stdin();
        snprintf(n.target_value, MAX_STR, "%d", v);
    } else {
        strcpy(n.target_value, "all");
    }

    enqueue(n);
    save_all_data();
    printf("  ✅ Notification created. ID = %d\n", n.id);
    log_activity(acc->username, "Created notification");
}

static void notif_list(OfficeAccount *acc) {
    check_expired_notifications();
    if (notif_queue.size == 0) { printf("  No notifications.\n"); return; }
    sort_by_priority();

    printf("\n  %-4s %-22s %-15s %-10s %-10s\n","ID","Title","Office","Priority","Target");
    printf("  -------------------------------------------------------------------\n");
    NotifNode *n = notif_queue.front;
    int shown = 0;
    while (n) {
        if (n->active && (acc->role == OFFICE_ROLE_SUPER || strcmp(n->office, acc->office_name)==0)) {
            printf("  %-4d %-22s %-15s %-10s %-10s\n",
                   n->id, n->title, n->office, prio_str(n->priority), tgt_str(n->target_type));
            shown++;
        }
        n = n->next;
    }
    if (!shown) printf("  No notifications for your office.\n");
}

static void notif_search(void) {
    printf("  Enter Notification ID: ");
    int id; scanf("%d",&id); clear_stdin();
    NotifNode *n = find_notif(id);
    if (!n) { printf("  Not found.\n"); return; }
    printf("\n  ID: %d\n", n->id);
    printf("  Title: %s\n", n->title);
    printf("  Office: %s\n", n->office);
    printf("  Priority: %s\n", prio_str(n->priority));
    printf("  Target: %s\n", tgt_str(n->target_type));
    printf("  Message: %s\n", n->message);
    printf("  Date: %s\n", n->created_at);
    printf("  Status: %s\n", n->active ? "Active" : "Inactive");
}

static void notif_deactivate(OfficeAccount *acc) {
    printf("  Enter Notification ID to remove: ");
    int id; scanf("%d",&id); clear_stdin();
    NotifNode *n = find_notif(id);
    if (!n) { printf("  Not found.\n"); return; }
    if (acc->role != OFFICE_ROLE_SUPER && strcmp(n->office, acc->office_name) != 0) {
        printf("  Access denied: you can only remove your own notifications.\n");
        return;
    }
    n->active = 0;
    save_all_data();
    printf("  ✅ Notification %d removed.\n", id);
    log_activity(acc->username, "Removed notification");
}

static void citizen_register(void) {
    Citizen *c = malloc(sizeof(Citizen));
    if (!c) { printf("Memory error.\n"); return; }
    c->id = cid_counter++;
    c->next = NULL;

    do {
        printf("  Name (letters and spaces only): ");
        fgets(c->name, MAX_STR, stdin);
        c->name[strcspn(c->name,"\n")] = 0;
        if(!is_valid_name(c->name)) {
            printf("  Invalid name format.\n");
        }
    } while(!is_valid_name(c->name));

    printf("  Region: ");
    fgets(c->region, MAX_STR, stdin);
    c->region[strcspn(c->region,"\n")] = 0;

    printf("  Status [0=Student 1=Worker 2=General]: ");
    scanf("%d",&c->status); clear_stdin();

    printf("  Education [0-5]: ");
    scanf("%d",&c->education); clear_stdin();

    c->next = citizen_list;
    citizen_list = c;
    save_all_data();
    printf("  ✅ Registered! Your ID = %d\n", c->id);
}

static void citizen_search(void) {
    printf("  Search by [1] ID  [2] Name: ");
    int ch; scanf("%d",&ch); clear_stdin();

    if (ch == 1) {
        printf("  Enter ID: ");
        int id; scanf("%d",&id); clear_stdin();
        Citizen *c = find_by_id(id);
        if (!c) { printf("  Not found.\n"); return; }
        printf("  ID: %d | Name: %s | Region: %s | Status: %s | Edu: %s\n",
               c->id, c->name, c->region, status_str(c->status), edu_str(c->education));
    } else {
        printf("  Enter name: ");
        char nm[MAX_STR];
        fgets(nm, MAX_STR, stdin); nm[strcspn(nm,"\n")]=0;
        Citizen *c = find_by_name(nm);
        if (!c) { printf("  Not found.\n"); return; }
        printf("  ID: %d | Name: %s | Region: %s\n", c->id, c->name, c->region);
    }
}

static int matches(Citizen *c, NotifNode *n) {
    if (!n->active) return 0;
    if (n->priority == PRIO_EMERGENCY) return 1;
    switch (n->target_type) {
        case TGT_ALL:       return 1;
        case TGT_REGION:    return strstr(c->region, n->target_value) ? 1 : 0;
        case TGT_STATUS:    return c->status == atoi(n->target_value);
        case TGT_EDUCATION: return c->education >= atoi(n->target_value);
        default:            return 0;
    }
}

static void view_my_alerts(void) {
    printf("  Enter your Citizen ID: ");
    int id; scanf("%d",&id); clear_stdin();
    Citizen *c = find_by_id(id);
    if (!c) { printf("  Citizen not found.\n"); return; }

    check_expired_notifications();
    sort_by_priority();
    printf("\n  Alerts for %s:\n", c->name);
    printf("  ------------------------------------\n");
    int found = 0;
    NotifNode *n = notif_queue.front;
    while (n) {
        if (matches(c, n)) {
            printf("  [%s] %s\n", prio_str(n->priority), n->title);
            printf("  From: %s | %s\n", n->office, n->created_at);
            printf("  %s\n\n", n->message);
            found++;
        }
        n = n->next;
    }
    if (!found) printf("  No alerts for you right now.\n");
}

static void show_statistics(void) {
    int total_citizens = 0, total_notif = 0, active_notif = 0;
    int students = 0, workers = 0, general = 0;
    int offices = 0;
    
    Citizen *c = citizen_list;
    while(c) {
        total_citizens++;
        if(c->status == 0) students++;
        else if(c->status == 1) workers++;
        else general++;
        c = c->next;
    }
    
    OfficeAccount *a = office_list;
    while(a) { offices++; a = a->next; }
    
    NotifNode *n = notif_queue.front;
    while(n) {
        total_notif++;
        if(n->active) active_notif++;
        n = n->next;
    }
    
    printf("\n📊 SYSTEM STATISTICS\n");
    printf("====================\n");
    printf("Office Accounts: %d\n", offices);
    printf("Total Citizens: %d\n", total_citizens);
    printf("  - Students: %d\n", students);
    printf("  - Workers: %d\n", workers);
    printf("  - General: %d\n", general);
    printf("Total Notifications: %d\n", total_notif);
    printf("Active Notifications: %d\n", active_notif);
}

static void menu_office_super(OfficeAccount *acc) {
    int ch;
    do {
        printf("\n╔══════════════════════════════════╗\n");
        printf("║  SUPER ADMIN MENU                ║\n");
        printf("╠══════════════════════════════════╣\n");
        printf("║  1. Create Notification          ║\n");
        printf("║  2. List Notifications           ║\n");
        printf("║  3. Search Notification          ║\n");
        printf("║  4. Remove Notification          ║\n");
        printf("║  5. Create Office Account        ║\n");
        printf("║  6. List Office Accounts         ║\n");
        printf("║  7. Toggle Account Status        ║\n");
        printf("║  8. Delete Account               ║\n");
        printf("║  9. Reset Password               ║\n");
        printf("║ 10. View Statistics              ║\n");
        printf("║ 11. Save Data                     ║\n");
        printf("║  0. Logout                       ║\n");
        printf("╚══════════════════════════════════╝\n");
        printf("Choice: ");
        if (scanf("%d",&ch)!=1){clear_stdin();ch=-1;continue;}
        clear_stdin();
        switch(ch) {
            case 1: notif_create(acc); break;
            case 2: notif_list(acc); break;
            case 3: notif_search(); break;
            case 4: notif_deactivate(acc); break;
            case 5: sa_create_account(); break;
            case 6: sa_list_accounts(); break;
            case 7: sa_toggle_account(); break;
            case 8: sa_delete_account(acc); break;
            case 9: sa_reset_password(); break;
            case 10: show_statistics(); break;
            case 11: save_all_data(); break;
            case 0: printf("  Logged out.\n"); break;
            default: printf("  Invalid choice.\n");
        }
    } while (ch != 0);
}

static void menu_office_admin(OfficeAccount *acc) {
    int ch;
    do {
        printf("\n╔══════════════════════════════════╗\n");
        printf("║  ADMIN MENU [%s]\n", acc->office_name);
        printf("╠══════════════════════════════════╣\n");
        printf("║  1. Create Notification          ║\n");
        printf("║  2. List Notifications           ║\n");
        printf("║  3. Search Notification          ║\n");
        printf("║  4. Remove Notification          ║\n");
        printf("║  5. View Statistics              ║\n");
        printf("║  6. Save Data                    ║\n");
        printf("║  0. Logout                       ║\n");
        printf("╚══════════════════════════════════╝\n");
        printf("Choice: ");
        if (scanf("%d",&ch)!=1){clear_stdin();ch=-1;continue;}
        clear_stdin();
        switch(ch) {
            case 1: notif_create(acc); break;
            case 2: notif_list(acc); break;
            case 3: notif_search(); break;
            case 4: notif_deactivate(acc); break;
            case 5: show_statistics(); break;
            case 6: save_all_data(); break;
            case 0: printf("  Logged out.\n"); break;
            default: printf("  Invalid choice.\n");
        }
    } while (ch != 0);
}

static void menu_citizen(void) {
    int ch;
    do {
        printf("\n╔══════════════════════════════╗\n");
        printf("║  CITIZEN PORTAL              ║\n");
        printf("╠══════════════════════════════╣\n");
        printf("║  1. Register                 ║\n");
        printf("║  2. Search Citizen           ║\n");
        printf("║  3. View My Alerts           ║\n");
        printf("║  4. View Statistics          ║\n");
        printf("║  0. Exit                     ║\n");
        printf("╚══════════════════════════════╝\n");
        printf("Choice: ");
        if (scanf("%d",&ch)!=1){clear_stdin();ch=-1;continue;}
        clear_stdin();
        switch(ch) {
            case 1: citizen_register(); break;
            case 2: citizen_search(); break;
            case 3: view_my_alerts(); break;
            case 4: show_statistics(); break;
            case 0: printf("  Goodbye!\n"); break;
            default: printf("  Invalid choice.\n");
        }
    } while (ch != 0);
}

int main(void) {
    load_all_data();
    
    printf("\n╔══════════════════════════════════╗\n");
    printf("║  CITIZEN ALERT SYSTEM v6.0      ║\n");
    printf("║          Zanzibar                ║\n");
    printf("╚══════════════════════════════════╝\n");

    int role;
    while (1) {
        printf("\nLogin as:\n");
        printf("0. Office Admin\n");
        printf("1. Citizen\n");
        printf("-1. Quit\n");
        printf("Choice: ");

        if (scanf("%d",&role)!=1) {
            clear_stdin();
            continue;
        }
        clear_stdin();

        if (role == -1) {
            save_all_data();
            break;
        }

        if (role == ROLE_OFFICE) {
            OfficeAccount *acc = office_login();
            if (!acc) continue;
            if (acc->role == OFFICE_ROLE_SUPER)
                menu_office_super(acc);
            else
                menu_office_admin(acc);
        } else {
            menu_citizen();
        }
    }

    OfficeAccount *a = office_list;
    while (a) { OfficeAccount *nx=a->next; free(a); a=nx; }

    Citizen *c = citizen_list;
    while (c) { Citizen *nx=c->next; free(c); c=nx; }

    NotifNode *n = notif_queue.front;
    while (n) { NotifNode *nx=n->next; free(n); n=nx; }

    printf("\n✅ System terminated safely.\n");
    return 0;
}
