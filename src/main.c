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

int main(void){
	char input_Buff[1024];

	printf("Initializing BASIC-BOT\n");
	for (;;){
		printf("<< ");

		fgets(input_Buff, sizeof input_Buff, stdin);
		normalize(input_Buff);

		// The scariest sight of my life
		if (strcmp(input_Buff, "hi") == 0){
			printf("hi, i'm BASIC-BOT\n");
		}
		else if (strcmp(input_Buff, "hello") == 0){
			printf("hello, i'm BASIC-BOT\n");
		}
		else if (strstr(input_Buff, "who are you")){
			printf("i'm BASIC-BOT bro\n");
		}
		else if (strstr(input_Buff, "your name")){
			printf("BASIC-BOT\n");
		}
		else if (strstr(input_Buff, "can you do")){
			printf("i can't do anything\n");
		}
		else if (strstr(input_Buff, "who made you")){
			printf("a c developer made me\n");
		}
		else if (strstr(input_Buff, "who created you")){
			printf("a c developer made me\n");
		}
		else if (strstr(input_Buff, "are you human")){
			printf("no, i'm a program\n");
		}
		else if (strstr(input_Buff, "are you a human")){
			printf("no, i'm a program\n");
		}
		else if (strstr(input_Buff, "are you real")){
			printf("no, i'm a program\n");
		}
		else if (strstr(input_Buff, "where are you")){
			printf("on your device\n");
		}
		else if (strstr(input_Buff, "help")){
			printf("i can't, i'm a bot. ask chatgpt, or a real person\n");
		}
		else if (strstr(input_Buff, "what time")){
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
