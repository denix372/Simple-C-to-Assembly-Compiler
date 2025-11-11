#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void equal(char *s) {
	printf("MOV e%cx, ", s[0]);
	if (strchr("abcd", s[4]))
		printf("e%cx\n", s[4]);
	else
		printf("%s\n", s + 4);
}

void logical(char *s) {
	if (strchr(s, '&'))
		printf("AND ");
	else if (strchr(s, '|'))
		printf("OR ");
	else if (strchr(s, '^'))
		printf("XOR ");

	printf("e%cx, ", s[0]);
	if (strchr("abcd", s[8]))
		printf("e%cx\n", s[8]);
	else
		printf("%s\n", s + 8);
}

void addsub(char *s) {
	if (strchr(s, '+'))
		printf("ADD ");
	else
		printf("SUB ");

	printf("e%cx, ", s[0]);
	if (strchr("abcd", s[8]))
		printf("e%cx\n", s[8]);
	else
		printf("%s\n", s + 8);
}

void muldiv(char *s) {
	if (strstr(s, " 0") && strchr(s, '/')) {
		printf("Error\n");
	} else if (strstr(s, "*") && s[0] == 'a') {
		printf("MUL ");
		if (strchr("abcd", s[8]))
			printf("e%cx\n", s[8]);
		else
			printf("%s\n", s + 8);
	} else {
		printf("MOV ");
		printf("e%cx, e%cx\n", 'a', s[0]);
		if (strchr(s, '*'))
			printf("MUL ");
		else
			printf("DIV ");

		if (strchr("abcd", s[8]))
			printf("e%cx\n", s[8]);
		else
			printf("%s\n", s + 8);

		printf("MOV ");
		printf("e%cx, e%cx\n", s[0], 'a');
	}
}

void shift(char *s) {
	if (strstr(s, ">>"))
		printf("SHR ");
	else
		printf("SHL ");

	printf("e%cx, ", s[0]);
	printf("%s\n", s + 9);
}

void cmp(char *s) {
	printf("CMP ");

	s[strlen(s) - 3] = '\0';

	if (strstr(s, "<=") || strstr(s, ">=") || strstr(s, "=="))
		printf("e%cx, %s\n", s[4], s + 9);
	else
		printf("e%cx, %s\n", s[4], s + 8);

	if (strstr(s, "<="))
		printf("JG ");
	else if (strstr(s, ">="))
		printf("JL ");
	else if (strstr(s, "<"))
		printf("JGE ");
	else if (strstr(s, ">"))
		printf("JLE ");
	else
		printf("JNE ");
	printf("end_label\n");
}

void end(void) {
	printf("end_label:\n");
}

void whileloop(char *s) {
	printf("start_loop:\n");
	printf("CMP ");

	s[strlen(s) - 3] = '\0';

	if (strstr(s, "<=") || strstr(s, ">=") || strstr(s, "=="))
		printf("e%cx, %s\n", s[7], s + 12);
	else
		printf("e%cx, %s\n", s[7], s + 11);

	if (strstr(s, "<="))
		printf("JG ");
	else if (strstr(s, ">="))
		printf("JL ");
	else if (strstr(s, "<"))
		printf("JGE ");
	else if (strstr(s, ">"))
		printf("JLE ");
	else
		printf("JNE ");
	printf("end_label\n");
}

void forloop(char *s) {
	printf("MOV e%cx, 0\n", s[5]);
	printf("start_loop:\n");

	char aux[strlen(s) - 12];
	strncpy(aux, s, strlen(s) - 13);
	aux[strlen(s) - 13] = '\0';
	strcpy(s, aux);

	printf("CMP ");

	if (strstr(s, "<=") || strstr(s, ">=") || strstr(s, "=="))
		printf("e%cx, %s\n", s[12], s + 17);
	else
		printf("e%cx, %s\n", s[12], s + 16);

	if (strstr(s, "<="))
		printf("JG ");
	else if (strstr(s, ">="))
		printf("JL ");
	else if (strstr(s, "<"))
		printf("JGE ");
	else if (strstr(s, ">"))
		printf("JLE ");
	else
		printf("JNE ");
	printf("end_label\n");
}

void *my_memcpy(void *dest, const void *src, size_t n) {
	if (src < dest && dest < src + n) {
		for (int i = n - 1; i >= 0; i--)
			*((char *)dest + i) = *((char *)src + i);
	} else {
		for (size_t i = 0; i < n; i++)
			*((char *)dest + i) = *((char *)src + i);
	}
	return dest;
}

int main(void) {
	char s[256], indx;
	int ok = 0, okfor = 0;
	while (fgets(s, 256, stdin)) {
		s[strlen(s) - 1] = '\0';
		if (strchr(s, ';'))
			s[strlen(s) - 1] = '\0';
		if (s[0] == '\t')
			// sau memmove(s, s + 1, strlen(s));
			my_memcpy(s, s + 1, strlen(s));

		if (strstr(s, "if")) {
			cmp(s);
		} else if (strstr(s, "while")) {
			whileloop(s);
			ok = 1;
		} else if (strstr(s, "for")) {
			forloop(s);
			ok = 1;
			okfor = 1;
			indx = s[5];
		} else if (strchr(s, '}')) {
			if (okfor == 1)
				printf("ADD e%cx, 1\n", indx);
			if (ok == 1)
				printf("JMP start_loop\n");
			if (okfor == 1)
				printf("end_loop:\n");
			else
				printf("end_label:\n");
			ok = 0;
			okfor = 0;
		} else if (strstr(s, ">>") || strstr(s, "<<"))
			shift(s);
		else if (strchr(s, '&') || strchr(s, '|') || strchr(s, '^'))
			logical(s);
		else if (strchr(s, '*') || strchr(s, '/'))
			muldiv(s);
		else if (strchr(s, '+') || strchr(s, '-'))
			addsub(s);
		else
			equal(s);
	}
}
