/* Simple School Management System   Compile: gcc sms_simple.c -o sms   Run: ./sms
   Type names without spaces (use _ instead, e.g. Ann_Lee).
   Logins: Admin = admin123 | Management = mgmt123 | Teacher = ID + contact
           Student = ID + DOB | Guardian = ID + contact                        */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100
#define SUB 3

typedef struct {                       /* everything about one student in one place */
    int id, roll, present, total;
    char name[30], cls[10], sec[5], dob[12], gender, guardian[30], contact[15], lastDate[12];
    float marks[SUB], fee, paid;       /* marks = -1 means not entered yet */
} Student;
typedef struct { int id, subj; char name[30], desig[20], contact[15]; } Teacher;

Student S[MAX]; Teacher T[MAX]; int nS, nT;
char *subjects[SUB] = {"Math", "English", "Science"};

/* ---------- input ---------- */
int getInt(char *m) {
    int x, r; printf("%s", m);
    while ((r = scanf("%d", &x)) != 1) { if (r == EOF) exit(0); scanf("%*s"); printf("Invalid, try again: "); }
    return x;
}
float getFloat(char *m) {
    float x; int r; printf("%s", m);
    while ((r = scanf("%f", &x)) != 1) { if (r == EOF) exit(0); scanf("%*s"); printf("Invalid, try again: "); }
    return x;
}
int okDate(char *d) { return strlen(d) == 10 && d[2] == '-' && d[5] == '-'; }

/* ---------- file handling ---------- */
void save() {
    FILE *f = fopen("students.dat", "wb");
    if (f) { fwrite(&nS, sizeof nS, 1, f); fwrite(S, sizeof(Student), nS, f); fclose(f); }
    f = fopen("teachers.dat", "wb");
    if (f) { fwrite(&nT, sizeof nT, 1, f); fwrite(T, sizeof(Teacher), nT, f); fclose(f); }
}
void load() {
    FILE *f = fopen("students.dat", "rb");
    if (f) { if (fread(&nS, sizeof nS, 1, f) != 1 || nS < 0 || nS > MAX) nS = 0; else nS = fread(S, sizeof(Student), nS, f); fclose(f); }
    f = fopen("teachers.dat", "rb");
    if (f) { if (fread(&nT, sizeof nT, 1, f) != 1 || nT < 0 || nT > MAX) nT = 0; else nT = fread(T, sizeof(Teacher), nT, f); fclose(f); }
}

/* ---------- find ---------- */
int findS(int id) { for (int i = 0; i < nS; i++) if (S[i].id == id) return i; return -1; }
int findT(int id) { for (int i = 0; i < nT; i++) if (T[i].id == id) return i; return -1; }
int rollTaken(int id, char *c, char *s, int r) {
    for (int i = 0; i < nS; i++)
        if (S[i].id != id && !strcmp(S[i].cls, c) && !strcmp(S[i].sec, s) && S[i].roll == r) return 1;
    return 0;
}

/* ---------- manage students ---------- */
void showS(Student *s) { printf("%-5d %-15s %-5s %-4s %-4d %-11s %c %-15s %s\n", s->id, s->name, s->cls, s->sec, s->roll, s->dob, s->gender, s->guardian, s->contact); }
void headS() { printf("%-5s %-15s %-5s %-4s %-4s %-11s G %-15s %s\n", "ID", "Name", "Class", "Sec", "Roll", "DOB", "Guardian", "Contact"); }

void addStudent() {
    Student s; memset(&s, 0, sizeof s);
    if (nS >= MAX) { puts("List full."); return; }
    s.id = getInt("ID: ");
    if (s.id <= 0 || findS(s.id) >= 0) { puts("Invalid or duplicate ID."); return; }
    printf("Name: ");    scanf("%29s", s.name);
    printf("Class: ");   scanf("%9s", s.cls);
    printf("Section: "); scanf("%4s", s.sec);
    s.roll = getInt("Roll: ");
    if (s.roll <= 0 || rollTaken(s.id, s.cls, s.sec, s.roll)) { puts("Invalid roll or already used in this class/section."); return; }
    printf("DOB (dd-mm-yyyy): "); scanf("%11s", s.dob);
    if (!okDate(s.dob)) { puts("Wrong date format."); return; }
    printf("Gender (M/F): "); scanf(" %c", &s.gender);
    if (s.gender != 'M' && s.gender != 'F') { puts("Gender must be M or F."); return; }
    printf("Guardian: "); scanf("%29s", s.guardian);
    printf("Contact: ");  scanf("%14s", s.contact);
    for (int i = 0; i < SUB; i++) s.marks[i] = -1;
    S[nS++] = s; save(); puts("Student added.");
}
void updateStudent() {
    int i = findS(getInt("Student ID: ")); char c[10], sec[5]; int r;
    if (i < 0) { puts("Not found."); return; }
    printf("New class: ");   scanf("%9s", c);
    printf("New section: "); scanf("%4s", sec);
    r = getInt("New roll: ");
    if (r <= 0 || rollTaken(S[i].id, c, sec, r)) { puts("Invalid or duplicate roll."); return; }
    strcpy(S[i].cls, c); strcpy(S[i].sec, sec); S[i].roll = r;
    printf("New contact: "); scanf("%14s", S[i].contact);
    save(); puts("Updated.");
}
void deleteStudent() {
    int i = findS(getInt("Student ID: "));
    if (i < 0) { puts("Not found."); return; }
    for (; i < nS - 1; i++) S[i] = S[i + 1];
    nS--; save(); puts("Deleted (with its attendance, marks and fee).");
}
void searchStudent() {
    char k[30]; int found = 0;
    printf("ID or name: "); scanf("%29s", k); headS();
    for (int i = 0; i < nS; i++)
        if (atoi(k) == S[i].id || strstr(S[i].name, k)) { showS(&S[i]); found = 1; }
    if (!found) puts("Not found.");
}

/* ---------- manage teachers ---------- */
void showT(Teacher *t) { printf("%-5d %-15s %-8s %-12s %s\n", t->id, t->name, subjects[t->subj], t->desig, t->contact); }
void headT() { printf("%-5s %-15s %-8s %-12s %s\n", "ID", "Name", "Subject", "Designation", "Contact"); }

void addTeacher() {
    Teacher t; memset(&t, 0, sizeof t);
    if (nT >= MAX) { puts("List full."); return; }
    t.id = getInt("ID: ");
    if (t.id <= 0 || findT(t.id) >= 0) { puts("Invalid or duplicate ID."); return; }
    printf("Name: "); scanf("%29s", t.name);
    t.subj = getInt("Subject (1 Math, 2 English, 3 Science): ") - 1;
    if (t.subj < 0 || t.subj >= SUB) { puts("Invalid subject."); return; }
    printf("Designation: "); scanf("%19s", t.desig);
    printf("Contact: ");     scanf("%14s", t.contact);
    T[nT++] = t; save(); puts("Teacher added.");
}
void updateTeacher() {
    int i = findT(getInt("Teacher ID: "));
    if (i < 0) { puts("Not found."); return; }
    printf("New designation: "); scanf("%19s", T[i].desig);
    printf("New contact: ");     scanf("%14s", T[i].contact);
    save(); puts("Updated.");
}
void deleteTeacher() {
    int i = findT(getInt("Teacher ID: "));
    if (i < 0) { puts("Not found."); return; }
    for (; i < nT - 1; i++) T[i] = T[i + 1];
    nT--; save(); puts("Deleted.");
}
void searchTeacher() {
    char k[30]; int found = 0;
    printf("ID or name: "); scanf("%29s", k); headT();
    for (int i = 0; i < nT; i++)
        if (atoi(k) == T[i].id || strstr(T[i].name, k)) { showT(&T[i]); found = 1; }
    if (!found) puts("Not found.");
}

/* ---------- attendance ---------- */
void mark(Student *s, char *date, char st) {
    if (!strcmp(s->lastDate, date)) { printf("%s: already marked for %s\n", s->name, date); return; }
    s->total++; if (st == 'P') s->present++;
    strcpy(s->lastDate, date);
}
char getStatus() {
    char st;
    do { printf("P/A: "); scanf(" %c", &st); if (st == 'p') st = 'P'; if (st == 'a') st = 'A'; } while (st != 'P' && st != 'A');
    return st;
}
void markOne() {
    int i = findS(getInt("Student ID: ")); char d[12];
    if (i < 0) { puts("Not found."); return; }
    printf("Date (dd-mm-yyyy): "); scanf("%11s", d);
    if (!okDate(d)) { puts("Wrong date format."); return; }
    mark(&S[i], d, getStatus()); save();
}
void markClass() {
    char c[10], sec[5], d[12];
    printf("Class: "); scanf("%9s", c); printf("Section: "); scanf("%4s", sec);
    printf("Date (dd-mm-yyyy): "); scanf("%11s", d);
    if (!okDate(d)) { puts("Wrong date format."); return; }
    for (int i = 0; i < nS; i++)
        if (!strcmp(S[i].cls, c) && !strcmp(S[i].sec, sec)) { printf("%d %s  ", S[i].id, S[i].name); mark(&S[i], d, getStatus()); }
    save();
}

/* ---------- marks, grades, fees ---------- */
int done(Student *s) { for (int i = 0; i < SUB; i++) if (s->marks[i] < 0) return 0; return 1; }
float average(Student *s) { float t = 0; for (int i = 0; i < SUB; i++) t += s->marks[i]; return t / SUB; }
int passed(Student *s) {            /* average >= 40 and every subject >= 33 */
    if (average(s) < 40) return 0;
    for (int i = 0; i < SUB; i++) if (s->marks[i] < 33) return 0;
    return 1;
}
char *gradeOf(float a) { return a >= 80 ? "A+" : a >= 70 ? "A" : a >= 60 ? "B" : a >= 50 ? "C" : a >= 40 ? "D" : "F"; }

void enterMarks(int subj) {         /* a teacher enters marks only for his/her own subject */
    int i = findS(getInt("Student ID: ")); float m;
    if (i < 0) { puts("Not found."); return; }
    m = getFloat("Marks (0-100): ");
    if (m < 0 || m > 100) { puts("Marks must be 0-100."); return; }
    S[i].marks[subj] = m; save();
    if (done(&S[i])) printf("Avg %.2f  Grade %s  %s\n", average(&S[i]), gradeOf(average(&S[i])), passed(&S[i]) ? "PASS" : "FAIL");
    else puts("Saved (waiting for other subjects).");
}
void recordFee() {
    int i = findS(getInt("Student ID: ")); float p;
    if (i < 0) { puts("Not found."); return; }
    if (S[i].fee == 0) { S[i].fee = getFloat("Total fee: "); if (S[i].fee <= 0) { S[i].fee = 0; puts("Invalid fee."); return; } }
    p = getFloat("Amount paid now: ");
    if (p < 0 || S[i].paid + p > S[i].fee) { puts("Invalid amount."); return; }
    S[i].paid += p; save(); printf("Due: %.2f\n", S[i].fee - S[i].paid);
}

/* ---------- reports ---------- */
void attendanceReport() {
    printf("%-5s %-15s %-8s %-6s %s\n", "ID", "Name", "Present", "Total", "%");
    for (int i = 0; i < nS; i++)
        printf("%-5d %-15s %-8d %-6d %.1f\n", S[i].id, S[i].name, S[i].present, S[i].total, S[i].total ? 100.0 * S[i].present / S[i].total : 0.0);
}
void resultReport() {
    printf("%-5s %-15s %-8s %-6s %s\n", "ID", "Name", "Average", "Grade", "Status");
    for (int i = 0; i < nS; i++) {
        if (done(&S[i])) printf("%-5d %-15s %-8.2f %-6s %s\n", S[i].id, S[i].name, average(&S[i]), gradeOf(average(&S[i])), passed(&S[i]) ? "PASS" : "FAIL");
        else printf("%-5d %-15s incomplete\n", S[i].id, S[i].name);
    }
}
void classPerformance() {
    char c[10]; int n = 0, p = 0; float sum = 0;
    printf("Class: "); scanf("%9s", c);
    for (int i = 0; i < nS; i++)
        if (!strcmp(S[i].cls, c) && done(&S[i])) { n++; sum += average(&S[i]); p += passed(&S[i]); }
    if (n) printf("Class %s: %d students, average %.2f, passed %d, failed %d\n", c, n, sum / n, p, n - p);
    else puts("No complete results for this class.");
}
void feeReport() {
    printf("%-5s %-15s %-10s %-10s %s\n", "ID", "Name", "Fee", "Paid", "Due");
    for (int i = 0; i < nS; i++)
        if (S[i].fee > 0) printf("%-5d %-15s %-10.2f %-10.2f %.2f\n", S[i].id, S[i].name, S[i].fee, S[i].paid, S[i].fee - S[i].paid);
}
void reports() {
    int c;
    do {
        puts("\n--- REPORTS ---\n1 Students  2 Teachers  3 Attendance  4 Results  5 Class performance  6 Fees  0 Back");
        c = getInt("Choice: ");
        if (c == 1) { headS(); for (int i = 0; i < nS; i++) showS(&S[i]); }
        else if (c == 2) { headT(); for (int i = 0; i < nT; i++) showT(&T[i]); }
        else if (c == 3) attendanceReport();
        else if (c == 4) resultReport();
        else if (c == 5) classPerformance();
        else if (c == 6) feeReport();
    } while (c != 0);
}

/* ---------- student / guardian view ---------- */
void viewRecord(Student *s, int withFee) {
    headS(); showS(s);
    printf("Attendance: %d/%d days present\n", s->present, s->total);
    for (int i = 0; i < SUB; i++) {
        printf("%-8s ", subjects[i]);
        if (s->marks[i] < 0) puts("not entered"); else printf("%.1f\n", s->marks[i]);
    }
    if (done(s)) printf("Average %.2f  Grade %s  %s\n", average(s), gradeOf(average(s)), passed(s) ? "PASS" : "FAIL");
    if (withFee) printf("Fee %.2f  Paid %.2f  Due %.2f\n", s->fee, s->paid, s->fee - s->paid);
}

/* ---------- role menus ---------- */
void adminMenu() {
    int c;
    do {
        puts("\n== ADMIN ==\n1 Add student  2 Update student  3 Delete student  4 Search student\n"
             "5 Add teacher  6 Update teacher  7 Delete teacher  8 Search teacher\n"
             "9 Record fee  10 Mark attendance  11 Class attendance  12 Reports  0 Logout");
        c = getInt("Choice: ");
        switch (c) {
            case 1: addStudent(); break;     case 2: updateStudent(); break;
            case 3: deleteStudent(); break;  case 4: searchStudent(); break;
            case 5: addTeacher(); break;     case 6: updateTeacher(); break;
            case 7: deleteTeacher(); break;  case 8: searchTeacher(); break;
            case 9: recordFee(); break;      case 10: markOne(); break;
            case 11: markClass(); break;     case 12: reports(); break;
        }
    } while (c != 0);
}
void teacherMenu(int t) {
    int c;
    do {
        printf("\n== TEACHER (%s) ==\n1 Mark attendance  2 Class attendance  3 Enter marks  4 Reports  0 Logout\n", subjects[T[t].subj]);
        c = getInt("Choice: ");
        if (c == 1) markOne(); else if (c == 2) markClass();
        else if (c == 3) enterMarks(T[t].subj); else if (c == 4) reports();
    } while (c != 0);
}

int main() {
    load();
    for (;;) {
        int role, id = 0, i; char pw[30];
        puts("\n=== SCHOOL MANAGEMENT SYSTEM ===\n1 Admin  2 Teacher  3 Management  4 Student  5 Guardian  0 Exit");
        role = getInt("Login as: ");
        if (role == 0) break;
        if (role == 2 || role == 4 || role == 5) id = getInt("ID: ");
        printf("Password: "); scanf("%29s", pw);
        if (role == 1 && !strcmp(pw, ADMIN_PASS_PLACEHOLDER)) adminMenu();
        else if (role == 3 && !strcmp(pw, "mgmt123")) reports();
        else if (role == 2 && (i = findT(id)) >= 0 && !strcmp(pw, T[i].contact)) teacherMenu(i);
        else if (role == 4 && (i = findS(id)) >= 0 && !strcmp(pw, S[i].dob)) viewRecord(&S[i], 0);
        else if (role == 5 && (i = findS(id)) >= 0 && !strcmp(pw, S[i].contact)) viewRecord(&S[i], 1);
        else puts("Login failed.");
    }
    save(); puts("Goodbye!");
    return 0;
}
