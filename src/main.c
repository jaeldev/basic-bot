// Copyright (C) 2026 jaeldev
// SPDX-License-Identifier: GPL-3.0-only

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

void normalize(char *buff){
	for (size_t i = 0; buff[i] != '\0'; i++){
		buff[i] = (char)tolower((unsigned char)buff[i]);
	}
	buff[strcspn(buff, "\n")] = '\0';
}

int contains_all(char *text, const char *words[]){
	for (int i = 0; words[i] != NULL; i++){
		if (strstr(text, words[i]) == NULL){
			return 0;
		}
	}
	return 1;
}

// List of questions the user may ask
const char *ask_name[] = { "what", "your", "name", NULL };
const char *ask_time[] = { "what", "time", NULL };
const char *ask_who[] = { "who", "you", NULL };
const char *ask_can[] = { "can", "you", "do", NULL };
const char *ask_who_made[] = { "who", "made", "you", NULL };
const char *ask_who_create[] = {"who", "create", "you", NULL };
const char *ask_if_real[] = { "you", "real", NULL };
const char *ask_if_human[] = { "you", "human", NULL };
const char *ask_where[] = { "where", "you", NULL };

int main(void){
	char input_Buff[1024];

	printf("Initializing BASIC-BOT\n");
	for (;;){
		printf("<< ");

		// Experienced it first hand when I accidentally pressed CTRL-D instead of CTRL-C
		if (fgets(input_Buff, sizeof input_Buff, stdin) == NULL){
			break;
		}
		
		normalize(input_Buff);

		// The scariest sight of my life
		if (strcmp(input_Buff, "hi") == 0){
			printf("hi, i'm BASIC-BOT\n");
		}
		else if (strcmp(input_Buff, "hello") == 0){
			printf("hello, i'm BASIC-BOT\n");
		}
		else if (contains_all(input_Buff, ask_name)){
			printf("BASIC-BOT\n");
		}
		else if (contains_all(input_Buff, ask_can)){
			printf("i can't do anything\n");
		}
		else if (contains_all(input_Buff, ask_who_made) || contains_all(input_Buff, ask_who_create)){
			printf("a c developer made me\n");
		}
		else if (contains_all(input_Buff, ask_who)){
					printf("i'm BASIC-BOT bro\n");
		}
		else if (contains_all(input_Buff, ask_if_real) || contains_all(input_Buff, ask_if_human)){
			printf("no, i'm a program\n");
		}
		else if (contains_all(input_Buff, ask_where)){
			printf("on your device\n");
		}
		else if (strstr(input_Buff, "help")){
			printf("i can't, i'm a bot. ask chatgpt, or a real person\n");
		}
		else if (contains_all(input_Buff, ask_time)){
			time_t now = time(NULL);
			struct tm *local = localtime(&now);
			char timeText[96];
			if (local != NULL && strftime(timeText, sizeof timeText, "%Y-%m-%d %H:%M:%S", local) > 0){
				printf("it's %s\n", timeText);
			}
		}
		else if (strcmp(input_Buff, "exit") == 0){
			printf("ok\n");
			break;
		}
		else {
			printf("i don't understand that yet\n");
		}
	}
	return 0;
}
