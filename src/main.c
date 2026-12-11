#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"
#include "address.h"
#include "lru.h"
#include "executor.h"
#include "stats.h"

// ── READ JOB FILE ─────────────────────────────────────────

void readJobFile(char *filename) {

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror(filename);
        exit(1);
    }

    char line[MAX_LINE_LEN];
    int  readingData = 0;

    while (fgets(line, sizeof(line), fp)) {

        line[strcspn(line, "\r\n")] = '\0';      // handles LF and CRLF

        // $AMJ — start of new job
        if (strncmp(line, "$AMJ", 4) == 0) {

            resetForNextJob();
            initMemory();
            readingData = 0;

            int jobId = 0;
            sscanf(line + 4, "%4d", &jobId);
            resetStats(jobId);
        }

        // $DTA — start of data section
        else if (strncmp(line, "$DTA", 4) == 0) {
            readingData  = 1;
            dataPointer  = 0;
            dataCount    = 0;
        }

        // $END — end of job, execute and print stats
        else if (strncmp(line, "$END", 4) == 0) {
            executeUserProgram();
            printStats();

            FILE *out = fopen(outputFileName, "a");
            if (out) {
                fprintf(out, "\n\n");
                fclose(out);
            } else {
                perror(outputFileName);
            }
        }

        // DATA lines
        else if (readingData) {
            if (dataCount >= MAX_DATA_LINES) {
                fprintf(stderr, "Warning: too many data lines, ignoring: %s\n", line);
                continue;
            }
            strncpy(dataBuffer[dataCount], line, MAX_LINE_LEN - 1);
            dataBuffer[dataCount][MAX_LINE_LEN - 1] = '\0';
            dataCount++;
        }

        // PROGRAM lines
        else {
            int i   = 0;
            int len = (int)strlen(line);

            while (i < len) {

                if (secMemPointer >= SEC_MEM_SIZE) {
                    fprintf(stderr, "Error: secondary memory full, "
                                    "program truncated\n");
                    break;
                }

                char instr[INSTR_SIZE + 1] = {0};

                if (line[i] == 'H') {
                    instr[0] = 'H';
                    i++;
                } else {
                    for (int j = 0; j < INSTR_SIZE && i < len; j++, i++)
                        instr[j] = line[i];
                }

                strncpy(secMemory[secMemPointer], instr, INSTR_SIZE);
                secMemory[secMemPointer][INSTR_SIZE] = '\0';
                secMemPointer++;
            }
        }
    }

    fclose(fp);
}

// ── MAIN ──────────────────────────────────────────────────

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <job_file>\n", argv[0]);
        return 1;
    }

    // clear output file once at start; jobs then append
    FILE *out = fopen(outputFileName, "w");
    if (!out) {
        perror(outputFileName);
        return 1;
    }
    fclose(out);

    readJobFile(argv[1]);
    return 0;
}