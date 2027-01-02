// Copyright (C) 2027 jaeldev
// SPDX-License-Identifier: GPL-3.0-only

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <espeak-ng/speak_lib.h>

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

void speak_text(char *text){
	espeak_Synth(text, strlen(text) + 1, 0, POS_CHARACTER, 0, espeakCHARS_AUTO, NULL, NULL);
	espeak_Synchronize();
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
const char *ask_how_are[] = { "how", "are", "you", NULL };
const char *ask_how_old[] = { "how", "old", "you", NULL };

int main(void){
	char input_Buff[1024];

	printf("Initializing BASIC-BOT\n");
	int sample_rate = espeak_Initialize(AUDIO_OUTPUT_PLAYBACK, 0, NULL, 0);
    if (sample_rate == -1) {
        fprintf(stderr, "Failed to initialize eSpeak NG\n");
        return 1;
    }

    espeak_SetVoiceByName("en");
    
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
			speak_text("hi, i'm BASIC-BOT");
		}
		else if (strcmp(input_Buff, "hello") == 0){
			printf("hello, i'm BASIC-BOT\n");
			speak_text("hello, i'm BASIC-BOT");
		}
		else if (contains_all(input_Buff, ask_name)){
			printf("BASIC-BOT\n");
			speak_text("BASIC-BOT");
		}
		else if (contains_all(input_Buff, ask_can)){
			printf("i can't do anything\n");
			speak_text("i can't do anything");
		}
		else if (contains_all(input_Buff, ask_who_made) || contains_all(input_Buff, ask_who_create)){
			printf("a c developer made me\n");
			speak_text("a c developer made me");
		}
		else if (contains_all(input_Buff, ask_who)){
			printf("i'm BASIC-BOT bro\n");
			speak_text("i'm BASIC-BOT bro");
		}
		else if (contains_all(input_Buff, ask_how_old)){
			printf("i don't have age bro\n");
			speak_text("i don't have age bro");
		}
		else if (contains_all(input_Buff, ask_how_are)){
			printf("i'm fine bruh, plus i don't have feelings\n");
			speak_text("i'm fine bruh, plus i don't have feelings\n");
		}
		else if (contains_all(input_Buff, ask_if_real) || contains_all(input_Buff, ask_if_human)){
			printf("no, i'm a program\n");
			speak_text("no, i'm a program");
		}
		else if (contains_all(input_Buff, ask_where)){
			printf("on your device\n");
			speak_text("on your device");
		}
		else if (strstr(input_Buff, "help")){
			printf("i can't, i'm a bot. ask chatgpt, or a real person\n");
			speak_text("i can't, i'm a bot. ask chatgpt, or a real person");
		}
		else if (strstr(input_Buff, "joke")){
			printf("why did the chicken cross the road? to get to the other side\n");
			speak_text("why did the chicken cross the road? to get to the other side");
		}
		else if (strstr(input_Buff, "thank")){
			printf("yw, bro\n");
			speak_text("you're welcome, bro");
		}
		else if (strstr(input_Buff, "dumb") || strstr(input_Buff, "idiot") || strstr(input_Buff, "stupid")){
			printf("i'm just if statements bro, of course i am\n");
			speak_text("i'm just if statements bro, of course i am");
		}
		else if (contains_all(input_Buff, ask_time)){
			time_t now = time(NULL);
			struct tm *local = localtime(&now);
			char timeText[96];
			if (local != NULL && strftime(timeText, sizeof timeText, "It is %A, %B %d, %Y at %I:%M %p", local) > 0) {
			    printf("%s\n", timeText);
			    speak_text(timeText);
			}
		}
		else if (strcmp(input_Buff, "exit") || strcmp(input_Buff, "quit") || strcmp(input_Buff, "q") == 0){
			printf("ok\n");
			speak_text("okay");
			break;
		}
		else {
			printf("i don't understand that yet\n");
			speak_text("i don't understand that yet");
		}
	}
	espeak_Terminate();
	return 0;
}
