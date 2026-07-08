#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define REPORT_FILE "/tmp/sentinel_report.log"
#define TEST_LOG_PATH "test_log.txt"
#define SYSTEM_LOG_PATH "/var/log/system.log"

int alert_count = 0;

extern void show_cat_face(const char* level);
extern void show_banner();
extern void show_happy_cat();

void show_loading_cat(const char* action) {
    printf("\n🐾 Sentinel Cat is %s", action);
    fflush(stdout);
    for (int i = 0; i < 10; i++) {
        printf(".");
        fflush(stdout);
        sleep(1);  
    }
    printf(" ฅ^•ﻌ•^ฅ\n");
}


void save_report(const char* level, const char* message) {
    FILE* file = fopen(REPORT_FILE, "a");
    if (!file) {
        perror("Unable to open report file");
        return;
    }

    time_t now = time(NULL);

    const char* yellow = "\033[1;33m";
    const char* red    = "\033[1;31m";
    const char* green  = "\033[1;32m";
    const char* reset  = "\033[0m";

    fprintf(file, "[Sentinel Report]\n");
    fprintf(file, "%sTime:%s %s", yellow, reset, ctime(&now));
    fprintf(file, "%sLevel:%s %s\n", red, reset, level);
    fprintf(file, "%sMessage:%s %s\n", green, reset, message);
    fprintf(file, "----------------------------------------\n");
    fclose(file);
}

const char* analyze_line(const char* line) {
    if (strstr(line, "CRITICAL")) return "CRITICAL";
    if (strstr(line, "WARNING")) return "WARNING";
    return "INFO";
}

void show_alert(const char* level, const char* message) {
    show_loading_cat("analyzing");

    if (strcmp(level, "CRITICAL") == 0) {
        printf("\033[1;41m[ALERT] CRITICAL THREAT DETECTED!\033[0m\n");
        printf("\a");
    } else if (strcmp(level, "WARNING") == 0) {
        printf("\033[1;43m[WARNING] Suspicious activity found.\033[0m\n");
        printf("\a");
    }

    usleep(400000);
    printf("😾 [Alert %s] %s", level, message);
    show_cat_face(level);
}

void print_colored_line(const char* line) {
    if (strstr(line, "Time:")) {
        printf("\033[1;33m%s\033[0m", line);
    } else if (strstr(line, "Level:")) {
        printf("\033[1;31m%s\033[0m", line);
    } else if (strstr(line, "Message:")) {
        printf("\033[1;32m%s\033[0m", line);
    } else {
        printf("%s", line);
    }
}

void show_all_reports() {
    show_loading_cat("opening report");

    FILE* file = fopen(REPORT_FILE, "r");
    if (!file) {
        file = fopen(REPORT_FILE, "w");
        if (!file) {
            perror("Unable to create report file");
            return;
        }
        fclose(file);
        printf("\033[1;33mNo reports found at the moment.\033[0m\n");
        return;
    }

    char line[1024];
    int has_content = 0;

    printf("\n📄 All Sentinel Reports:\n");
    while (fgets(line, sizeof(line), file)) {
        has_content = 1;
        print_colored_line(line);
    }
    fclose(file);

    if (has_content) {
        printf("\a");
    } else {
        printf("\033[1;33mNo reports found at the moment.\033[0m\n");
    }
}

void show_filtered_report(const char* filter_level) {
    show_loading_cat("opening filtered report");

    FILE* file = fopen(REPORT_FILE, "r");
    if (!file) {
        perror("Unable to open report file");
        return;
    }

    char line[1024];
    int match = 0;
    int found = 0;

    printf("\n📄 Reports for level: %s\n", filter_level);

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Level:")) {
            match = strstr(line, filter_level) != NULL;
            if (match) {
                print_colored_line(line);
                found = 1;
            }
        } else if (match) {
            print_colored_line(line);
        }
    }
    fclose(file);

    if (found) {
        printf("\a");
    } else {
        printf("\033[1;33mNo %s reports found at the moment.\033[0m\n", filter_level);
    }
}

void clear_report() {
    FILE* file = fopen(REPORT_FILE, "w");
    if (!file) {
        perror("Unable to clear report file");
        return;
    }
    fclose(file);
    printf("\033[1;32m[All reports cleared successfully]\033[0m\n");
}

void start_monitoring(const char* log_path) {
    show_loading_cat("preparing to analyze logs");  // تأثير التحميل قبل فتح الملف

    FILE* log = fopen(log_path, "r");
    if (!log) {
        perror("Unable to open system log");
        return;
    }

    char line[1024];
    int found_alert = 0;

    printf("\033[1;36m[Sentinel Cat started monitoring...]\033[0m\n");

    while (fgets(line, sizeof(line), log)) {
        const char* level = analyze_line(line);
        if (strcmp(level, "INFO") != 0) {
            found_alert = 1;
            alert_count++;
            show_alert(level, line);
            save_report(level, line);
        }
    }

    fclose(log);

    if (!found_alert) {
        printf("\033[1;32m[System appears normal — no alerts found.]\033[0m\n");
        show_happy_cat();
    }

    printf("\n\033[1;36m✅ Monitoring session ended.\033[0m\a\n");

    while (1) {
        char choice[64];
        printf("\nWhat would you like to do next?\n");
        printf("  [report] Show all saved reports\n");
        printf("  [report WARNING] Show warning-level reports\n");
        printf("  [report CRITICAL] Show critical-level reports\n");
        printf("  [clear]  Clear all reports\n");
        printf("  [start test]     Monitor test_log.txt\n");
        printf("  [start system]   Monitor system log\n");
        printf("  [exit]   Exit the program\n");
        printf("Your choice: ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0;

        if (strncmp(choice, "report", 6) == 0) {
            char* level = choice + 6;
            while (*level == ' ') level++;
            if (strlen(level) == 0) {
                show_all_reports();
            } else if (strcmp(level, "WARNING") == 0 || strcmp(level, "CRITICAL") == 0) {
                show_filtered_report(level);
            } else {
                printf("❌ Unknown report level: %s\n", level);
            }
        } else if (strcmp(choice, "clear") == 0) {
            clear_report();
        } else if (strncmp(choice, "start", 5) == 0) {
            char* target = choice + 5;
            while (*target == ' ') target++;
            if (strcmp(target, "test") == 0) {
                start_monitoring(TEST_LOG_PATH);
                return;
            } else if (strcmp(target, "system") == 0) {
                start_monitoring(SYSTEM_LOG_PATH);
                return;
            } else {
                printf("❌ Unknown log source: %s\n", target);
            }
        } else if (strcmp(choice, "exit") == 0) {
            printf("👋 Exiting Sentinel Cat. Stay safe!\n");
            break;
        } else {
            printf("❌ Unknown command: %s\n", choice);
        }
    }
}

int main(int argc, char* argv[]) {
    show_banner();

    const char* default_log_path = SYSTEM_LOG_PATH;

    if (argc >= 2) {
        if (strcmp(argv[1], "--start") == 0) {
            const char* log_path = (argc == 3) ? argv[2] : default_log_path;
            start_monitoring(log_path);
            return 0;
        } else if (strcmp(argv[1], "--clear") == 0) {
            clear_report();
            return 0;
        } else if (strcmp(argv[1], "--report") == 0) {
            if (argc == 3) {
                if (strcmp(argv[2], "ALL") == 0) {
                    show_all_reports();
                } else if (strcmp(argv[2], "WARNING") == 0 || strcmp(argv[2], "CRITICAL") == 0) {
                    show_filtered_report(argv[2]);
                } else {
                    printf("❌ Unknown report level: %s\n", argv[2]);
                }
            } else {
                printf("❌ Please specify a report level: ALL, WARNING, or CRITICAL\n");
            }
            return 0;
        } else {
            printf("❌ Unknown option: %s\n", argv[1]);
            return 1;
        }
    }

    // إذا لم يتم تمرير أي وسيط
    printf("Usage:\n");
    printf("  ./sentinel_cat --start [log_file]   Start monitoring system logs\n");
    printf("  ./sentinel_cat --report ALL         Show all saved reports\n");
    printf("  ./sentinel_cat --report WARNING     Show warning-level reports\n");
    printf("  ./sentinel_cat --report CRITICAL    Show critical-level reports\n");
    printf("  ./sentinel_cat --clear              Clear all reports\n");

    return 0;
}
