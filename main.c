#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

struct Record {
    char name[50];
    char phone[15];
    float bill;
    struct Record *next;
};

struct Record *head = NULL;

void clearFile(const char *name) {
    FILE *f = fopen(name, "w");
    if (f) fclose(f);
}

void handleRequest() {
    FILE *req = fopen("request.txt", "r");
    if (!req) return;

    FILE *res = fopen("response.txt", "w");

    char cmd[20];
    char line[100];

    if (!fgets(cmd, sizeof(cmd), req)) {
        fclose(req);
        fclose(res);
        return;
    }

    cmd[strcspn(cmd, "\n")] = 0; // remove newline

    if (strcmp(cmd, "ADD") == 0) {
        char name[50], phone[15];
        float bill;

        fgets(name, sizeof(name), req);
        fgets(phone, sizeof(phone), req);
        fgets(line, sizeof(line), req);

        name[strcspn(name, "\n")] = 0;
        phone[strcspn(phone, "\n")] = 0;
        bill = atof(line);

        struct Record *n = malloc(sizeof(struct Record));
        strcpy(n->name, name);
        strcpy(n->phone, phone);
        n->bill = bill;
        n->next = head;
        head = n;

        fprintf(res, "SUCCESS: Record added\n");
    }
    else if (strcmp(cmd, "VIEW") == 0) {
        struct Record *t = head;
        if (!t) fprintf(res, "No records found\n");
        while (t) {
            fprintf(res, "Name:%s Phone:%s Bill:%.2f\n",
                    t->name, t->phone, t->bill);
            t = t->next;
        }
    }
    else if (strcmp(cmd, "MODIFY") == 0) {
        char phone[15];
        float bill;

        fgets(phone, sizeof(phone), req);
        fgets(line, sizeof(line), req);

        phone[strcspn(phone, "\n")] = 0;
        bill = atof(line);

        struct Record *t = head;
        while (t && strcmp(t->phone, phone) != 0)
            t = t->next;

        if (t) {
            t->bill = bill;
            fprintf(res, "SUCCESS: Bill updated\n");
        } else {
            fprintf(res, "ERROR: Record not found\n");
        }
    }
    else if (strcmp(cmd, "PAYMENT") == 0) {
        char phone[15];

        fgets(phone, sizeof(phone), req);
        phone[strcspn(phone, "\n")] = 0;

        struct Record *t = head;
        while (t && strcmp(t->phone, phone) != 0)
            t = t->next;

        if (t)
            fprintf(res, "Customer:%s\nBill:%.2f\n",
                    t->name, t->bill);
        else
            fprintf(res, "ERROR: Record not found\n");
    }
    else {
        fprintf(res, "ERROR: Invalid command\n");
    }

    fclose(req);
    fclose(res);

    clearFile("request.txt");
}


int main() {
    printf("Backend running...\n");
    while (1) {
        handleRequest();
        sleep(1);   // polling interval
    }
    return 0;
}