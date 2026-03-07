#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

//027 파일모드
/*
//"r" - 읽기 모드로 파일을 연다. 만약 파일이 존재하지 않으면 오류가 발생한다.
//"w" - 쓰기 모드로 새로운 파일을 생성한다. 파일이 이미 존재하면 기존의 내용이 지워진다.
//"a" - 추가 모드로 파일을 연다. 만약 기존의 파일이 있으면 데이터가 파일의 끝에 추가된다. 파일이 없으면 새로운 파일을 만든다.
//"r+" - 읽기 모드로 파일을 연다. 쓰기 모드로 전환할 수 있다. 파일이 반드시 존재해야 한다.
//"w+" - 쓰기 모드로 새로운 파일을 생성한다. 읽기 모드로 전환할 수 있다. 파일이 이미 존재하면 기존의 내용이 지워진다.
//"a+" - 추가 모드로 파일을 연다. 읽기 모드로 전환할 수 있다. 데이터를 추가하면 EOF 마커를 추가된 데이터의 뒤로 이동시킨다. 파일이 없으면 새로운 파일을 만든다.
//"t" - 텍스트 파일 모드로 파일을 연다.
//"b" - 이진 파일 모드로 파일을 연다.

//027_1 "w"모드 - 초기화
//"w" 모드는 파일을 여는 순간 기존 내용을 싹 지운다.
int main()
{
	//data.txt 파일에 "Hello"라는 글자가 저장되어 있다고 가정
	FILE* fp = fopen("data.txt", "w");

	if (fp != NULL)
	{
		fprintf(fp, "World\n"); //기존 "Hello"는 사라지고 "World"만 남음
		fclose(fp);
	}

	return 0;
}

//027_2 "a"모드 - 이어쓰기
//"a" 모드는 기존 내용 끝에 커서를 둔다.
int main()
{
	//data.txt 파일에 "Hello"라는 글자가 저장되어 있다고 가정
	FILE* fp = fopen("data.txt", "a");

	if (fp != NULL)
	{
		fprintf(fp, " World\n"); //기존 "Hello" 뒤에 붙음
		fclose;
	}

	return 0;
}

//027_3 "r+"모드 - 중간 수정하기
//"r+" 모드는 파일을 지우지 않고 커서를 맨 앞에 둔다.
int main()
{
	//data.txt 파일에 12345가 저장되어있다고 가정
	FILE* fp = fopen("data.txt", "r+");

	if (fp != NULL)
	{
		fprintf(fp, "AB"); //12345 에서 앞의 두 글자만 덮어쓴다. -> AB345가 된다.
		fclose;
	}

	return 0;
}

//027_4 "t"모드, "b"모드
//무엇을 다루느냐의 차이, 모드 뒤에 붙여서 쓴다. (예: rt, wb)
//"t"모드 - 우리가 읽을 수 있는 글자(메모장)을 다룰 때 쓴다. (생략 가능, 기본값) (예: 소설, 소스 코드, 로그 파일)
//"b"모드 - 글자가 아닌 데이터 그 자체를 다룰 때 쓴다. (예: 이미지(jpg), 음악(mp3), 동영상(avg), 실행 파일(exe) 이런 파일을 "t"모드로 열면 데이터가 깨져서 파일이 망가진다.)

//027_5_1 문자 단위 입출력
int main()
{
	FILE* fp = NULL;

	fp = fopen("sample.txt", "w");

	if (fp == NULL)
	{
		printf("파일 열기 실패\n");
	}

	else
	{
		printf("파일 열기 성공\n");
	}

	fputc('a', fp);
	fputc('b', fp);
	fputc('c', fp);

	fclose(fp);

	return 0;
}

//027_5_2 문자열 단위 입출력
#include <stdlib.h>
#include <string.h>

int main()
{
	FILE* fp1, * fp2;

	char file1[100], file2[100];
	char buffer[100];

	printf("원본 파일 이름: ");
	scanf("%s", file1);

	printf("복사 파일 이름: ");
	scanf("%s", file2);

	if ((fp1 = fopen(file1, "r")) == NULL)
	{
		fprintf(stderr, "원본 파일 %s를 열 수 없습니다.\n", file1);

		return 1;
	}

	if ((fp2 = fopen(file2, "w")) == NULL)
	{
		fprintf(stderr, "복사 파일 %s를 열 수 없습니다.\n", file2);
		fclose(fp1);

		return 1;
	}

	while (fgets(buffer, 100, fp1) != NULL)
	{
		fputs(buffer, fp2);
	}

	printf("파일 복사가 완료되었습니다.\n");

	fclose(fp1);
	fclose(fp2);

	return 0;
}

//027_6 텍스트 파일에서 특정 문자열 탐색
#include <stdlib.h>
#include <string.h>

int main()
{
	FILE* fp;
	char fname[128];
	char buffer[256];
	char word[256];
	int line_num = 0;

	fp = fopen("sample.txt", "a");

	printf("입력 파일 이름을 입력하시오: ");
	scanf("%s", fname);

	printf("탐색할 단어를 입력하시오: ");
	scanf("%s", word);

	if ((fp = fopen(fname, "r")) == NULL)
	{
		fprintf(stderr, "파일 %s를 열 수 없습니다.\n", fname);

		exit(1);
	}

	while (fgets(buffer, 256, fp))
	{
		line_num++;

		printf("[%d번째 줄 읽기 성공]: %s", line_num, buffer);

		if (strstr(buffer, word))
		{
			printf("%s: %d번째 줄에 있는 단어 %s가 발견되었습니다.\n", fname, line_num, word);
		}
	}

	fclose(fp);

	return 0;
}

//027_7 형식화 된 입출력
#include <stdlib.h>
#include <string.h>

int main()
{
	FILE* fp;
	char fname[100];
	int number, count = 0;
	char name[20];
	float score, total = 0.0;

	printf("성적 파일 이름을 입력하시오: ");
	scanf("%s", fname);

	if ((fp = fopen(fname, "w")) == NULL)
	{
		fprintf(stderr, "성적 파일 %s를 열 수 없습니다.\n", fname);

		exit(1);
	}

	while (1)
	{
		printf("학번, 이름, 성적을 입력하시오(음수이면 종료): ");

		if (scanf("%d", &number) != 1 || number < 0)
		{
			break;
		}

		scanf("%s %f", name, &score);
		fprintf(fp, "%d %s %f\n", number, name, score);
	}

	fclose(fp);

	if ((fp = fopen(fname, "r")) == NULL)
	{
		fprintf(stderr, "성적 파일 %s를 열 수 없습니다.\n", fname);

		exit(1);
	}

	while (fscanf(fp, "%d %s %f", &number, name, &score) == 3)
	{
		total += score;
		count++;
	}

	if (count > 0)
	{
		printf("평균 = %.2lf\n", total / count);
	}

	fclose(fp);

	return 0;
}
*/


//026_1 포인터활용_이중 포인터
/*
int main()
{
	int a = 100;
	int* p = &a;
	int** q = &p;

	//printf("a의 주소: %p\n", &a);
	
	//printf("\n");

	*p = 200;
	printf("a = %d\n", a);
	//printf("p의 주소: %p\n", *p);

	//printf("\n");

	**q = 300;
	printf("a = %d\n", a);
	//printf("q의 주소: %p", **q);

	//printf("\n");

	printf("*p + **q = %d\n", *p + **q);

	return 0;
}

//026_2 포인터활용_배열 포인터
int main()
{
	int a[5] = { 1, 2, 3, 4, 5 };
	int (*pa)[5];
	int i;

	pa = &a;

	for (i = 0; i < 5; i++)
	{
		printf("%d %p\n", (*pa)[i], pa[i]);
	}

	return 0;
}
*/


//025_1 구조체 입력, 출력
/*
struct student
{
	int number;
	char name[100];
	double grade;
};

int main()
{
	struct student s[100];

	int i, a;

	a = 0;

	printf("정보를 입력할 학생의 수: ");
	scanf("%d", &a);

	printf("\n\n");

	for (i = 0; i < a; i++)
	{
		printf("학생의 이름을 입력하시오: ");
		scanf("%s", s[i].name);

		printf("학생의 학번을 입력하시오: ");
		scanf("%d", &s[i].number);

		printf("학생의 학점을 입력하시오: ");
		scanf("%lf", &s[i].grade);

		printf("\n");

		while (getchar() != '\n');
	}

	printf("\n---학생들의 정보---\n");

	for (i = 0; i < a; i++)
	{
		printf("이름: %s, 학번: %d, 학점: %.1lf\n", s[i].name, s[i].number, s[i].grade);
	}

	return 0;
}

//025_2 구조체 변수의 대입, 비교
struct point
{
	int x;
	int y;
};

int main()
{
	struct point p1 = { 10, 20 };
	struct point p2 = { 30, 40 };

	p2 = p1;

	if ((p1.x == p2.x) && (p1.y == p2.y))
	{
		printf("p1 = p2\n");
	}

	else
	{
		printf("p1 != p2\n");
	}

	return 0;
}

//025_3 구조체 *포인터활용
//s.name, (*p).name, p->name 전부 같은 표현이다
//s.name - struct student 를 s로 씀
//(*p).name - 포인터는 괄호를 안쓰면 .이 직접참조라서 우선순위를 가져버리고, 컴파일 오류가 생긴다
//p->name 구조체 포인터로 구조체 멤버를 참조할 때 사용할 수 있다.
struct student
{
	int number;
	char name[100];
	double grade;
};

int main()
{
	struct student s = { 24, "홍길동", 4.3 };
	struct student* p;

	p = &s;

	printf("학번: %d, 이름: %s, 학점: %.1lf\n", s.number, s.name, s.grade);
	printf("학번: %d, 이름: %s, 학점: %.1lf\n", (*p).number, (*p).name, (*p).grade);
	printf("학번: %d, 이름: %s, 학점: %.1lf\n", p->number, p->name, p->grade);


	return 0;
}

//025_4_1 구조체와 함수
struct student
{
	int number;
	char name[100];
	double grade;
};

int equal(struct student a, struct student b);
//int equal(struct student a, struct student b);

int main()
{
	struct student a = { 20190001, "홍", 3.8 };
	struct student b = { 20190002, "김", 4.0 };

	if (equal(a, b) == 1)
	//if (equal(&a, &b) == 1)
	{
		printf("같은 학생\n");
	}

	else
	{
		printf("다른 학생\n");
	}

	return 0;
}

int equal(struct student s1, struct student s2)
//int equal(struct student *s1, struct student *s2)
{
	if (s1.number == s2.number)
	//if (s1->number == s2->number)
	{
		return 1;
	}

	else
	{
		return 0;
	}
}

//025_4_2 구조체 반환
struct student
{
	int number;
	char name[100];
	double grade;
};

struct student create();

int main()
{
	struct student a = { 20190001, "홍", 3.8 };
	struct student b;

	b = create();

	printf("%d %s %.1lf\n", b.number, b.name, b.grade);

	return 0;
}

struct student create()
{
	struct student s;

	s.number = 20190003;
	strcpy(s.name, "박");
	s.grade = 4.3;

	return s;
}

//025_4_3 구조체 최댓값 찾기
struct student
{
	int number;
	char name[100];
	double grade;
};

int main()
{
	struct student s[100];

	int i;
	int size = 0;

	for (i = 0; i < 2; i++)
	{
		printf("학번을 입력하시오: ");
		scanf("%d", &s[i].number);

		printf("이름을 입력하시오: ");
		scanf("%s", s[i].name);

		printf("학점을 입력하시오: ");
		scanf("%lf", &s[i].grade);
	}

	printf("\n\n");

	for (i = 0; i < 2; i++)
	{
		printf("학번: %d, 이름: %s, 학점: %.1lf\n", s[i].number, s[i].name, s[i].grade);
	}

	printf("\n");

	struct student st;

	size = sizeof(s) / sizeof(s[0]);
	st = s[0];

	for (i = 0; i < size; i++)
	{
		if (s[i].grade > st.grade)
		{
			st = s[i];
		}
	}

	printf("학점이 가장 높은 학생 - 이름: %s, 학번: %d, 학점: %.1lf\n", st.name, st.number, st.grade);

	return 0;
}
*/


//024 행맨 게임
/*
#include <string.h>

int check(char s[], char a[], char ch);

int main()
{
	char solution[100] = "meet at midnight";
	char answer[100] = "____ __ ________";
	char ch;
	int count = 0;

	printf("--- 행맨 게임 시작 ---\n");

	while (1)
	{
		printf("\n문자열: %s \n", answer);
		printf("글자를 추측하시오: ");
		ch = getchar();
		count++;

		if (check(solution, answer, ch) == 1)
		{
			printf("\n문자열: %s \n", answer);
			printf("\n*** 축하합니다! 정답을 모두 맞췄습니다! ***\n");
			
			break;
		}

		else if (count >= 18)
		{
			printf("\n문자열: %s \n", answer);
			printf("\n주어진 기회를 모두 소진하였습니다.\n");
			printf("프로그램을 종료합니다,\n");

			break;
		}
		
		getchar();
	}

	return 0;
}

int check(char s[], char a[], char ch)
{
	int i;
	
	for (i = 0; s[i] != NULL; i++)
	{
		if (s[i] == ch)
		{
			a[i] = ch;
		}
	}

	if (strcmp(s, a) == 0)
	{
		return 1;
	}

	else
	{
		return 0;
	}
}
*/

//023_1 문자열 복사, 연결
/*
#include <string.h>

int main()
{
	char string[80];

	//strcpy(s1, s2) s2를 s1에 복사한다.
	//strcat(s1, s2) s2를 s1의 끝에 붙여넣는다.
	strcpy(string, "Hello world from ");
	strcat(string, "strcpy ");
	strcat(string, "and ");
	strcat(string, "strcay!");
	printf("string = %s\n", string);

	return 0;
}

//023_2	문자열 비교
#include <string.h>

int main()
{
	char s1[80];
	char s2[80];

	int result;

	printf("첫 번째 단어를 입력하시오: ");
	scanf("%s", s1);

	printf("두 번째 단어를 입력하시오: ");
	scanf("%s", s2);

	result = strcmp(s1, s2);

	if (result < 0)
	{
		printf("%s가 %s보다 앞에 있습니다.\n", s1, s2);
	}

	else if (result == 0)
	{
		printf("%s가 %s와 같습니다.\n", s1, s2);
	}

	else
	{
		printf("%s가 %s보다 뒤에 있습니다.\n", s1, s2);
	}

	//switch (result)
	//{
	//	case 0: printf("%d, %s가 %s와 같습니다.\n", result, s1, s2);
	//	case -1: printf("%d, %s가 %s의 앞에 나와있는 단어입니다.\n", result, s1, s2);
	//	case 1: printf("%d, %s가 %s의 뒤에 나와있는 단어입니다.\n", result, s1, s2);
	//	default:;
	//}

	return 0;
}

//023_3 문자열 검색
#include <string.h>

int main()
{
	char s[] = "Genshin Impect, Honkai StarRail, Wethering Wave	, NIKKE";
	char c;
	//char c[100]; //문자열을 찾을 때
	//char* p; //모든 위치를 찾을 때는 필요하지 않음
	//int loc; //모든 위치를 찾을 때는 필요하지 않음
	int i = 0;
	int found_count = 0;

	printf(s);
	printf("\n찾고 싶은 문자를 입력하시오: ");
	scanf("%c", &c);
	//scanf("%s", &c); //문자열을 찾을 때

	printf("\n---검색 결과 ---\n");

	for (i = 0; s[i] != '\0'; i++)
	{
		if (s[i] == c)
		{
			printf("%c가 %d에서 발견되었습니다.\n", c, i);
			found_count++;
		}
	}

	if (found_count > 0)
	{
		printf("\n총 %d개의 \'%c\'가 발견되었습니다.\n", found_count, c);
	}

	else
	{
		printf("\'%c\'가 문자열에서 발견되지 않았습니다.\n", c);
	}

	//p = strchr(s, c); //한 문자의 위치 찾기
	//loc = (int)(p - s); //한 문자의 위치 찾기

	//if (p != NULL)
	//{
	//	printf("첫 번째 %c가 %d에서 발견되었습니다.\n", c, loc);
	//}

	//else
	//{
	//	printf("%c가 발견되지 않았습니다.\n", c);
	//}

	return 0;
}

//023_4 문자열 수치 변환
//sscanf(s, ...) 키보드 대신 문자열에 입력, 문자열 -> 수치로 변환
//sprintf(s, ...) 모니터에 출력하지 않고 문자열에 출력, 수치 -> 문자열로 변환
#include <string.h>

int main()
{
	char filename[100];
	char s[100];
	int i;

	for (i = 0; i < 16; i++)
	{
		strcpy(filename, "image");
		sprintf(s, "%d", i);
		strcat(filename, s);
		strcat(filename, ".jpg");
		printf("%s \n", filename);
	}

	return 0;
}
*/


//022 문자 처리 함수, 문자 변환 함수
/*
#include <ctype.h>

int main()
{
	int c;

	while ((c = getchar()) != EOF) //컨트롤 + z 누르면 종료
	{
		if (islower(c))
		{
			c = toupper(c);
		}
		putchar(c);
	}

	return 0;
}
*/


//021 문자열 입출력
/*
int main()
{
	char name[100];
	char address[100];

	printf("이름을 입력하시오: ");
	//scanf("%s", name);
	scanf("%s", &name[0]);
	printf("현재 거주하는 주소를 입력하시오: ");
	scanf("%s", address);

	printf("이름: %s\n", name);
	printf("주소: %s\n", address);

	return 0;
}

int main()
{
	char name[100];
	char address[100];

	//printf보다 puts가 더 실행이 빠르다
	//puts는 단순히 출력만 함
	//printf("이름을 입력하시오: ");
	puts("이름을 입력하시오: ");
	gets_s(name, 100); //최대 입력 개수 100

	//printf("현재 거주하는 주소를 입력하시오: ");
	puts("현재 거주하는 주소를 입력하시오: ");
	gets_s(address, 100);

	_putch('\n'); //라인을 자동으로 바꿈

	puts(name);
	puts(address);

	return 0;
}
*/

//020 문자 배열 초기화
/*
int main()
{
	int i;
	char str[] = "abc";

	//str[0] = 'a';
	//str[1] = 'b';
	//str[2] = 'c';
	//str[3] = '\0';

	i = 0;
	while (str[i] != '\0')
	{
		printf("%c", str[i]);
		i++;
	}
	printf("\n");

	printf(str);

	printf("\n");

	return 0;
}

int main()
{
	char str1[] = "Seoul";
	//char str1[6] = "Seoul";
	char str2[] = "is";
	//char str2[3] = { 'i', 's', '\0' };
	char str3[] = "the capital city of Korea.";

	printf("%s %s %s\n", str1, str2, str3);
	
	//printf(str1);
	//printf(str2);
	//printf(str3);

	return 0;
}

int main()
{
	char src[] = "The worst things to eat before you sleep";
	char dst[100];
	int i;

	printf("원본 문자열 = %s\n", src);

	for (i = 0; src[i] != '\0'; i++) //src[i] != '\0'은 src[i] != NULL과 같다
	{
		dst[i] = src[i];
	}
	dst[i] = '\0';

	printf("복사된 문자열 = %s\n", dst);

	return 0;
}

int main()
{
	char str[30] = "C language is easy";
	int i = 0;

	while(str[i] != '\0')
	{
		i++;
	}
	printf("문자열 \"%s\"의 길이는 %d입니다.\n", str, i);

	return 0;
}
*/

//019_1_1 포인터 배열
/*
int main()
{
	int a[] = { 10, 20, 30, 40, 50 };

	printf("&a[0] = %u\n", &a[0]);
	printf("&a[1] = %u\n", &a[1]);
	printf("&a[2] = %u\n", &a[2]);
	//ㄴ>자료형의 크기 4 byte 만큼 더해진다.

	printf("a = %u\n", a); //배열 이름 = 주소(a는 &a[0]과 같다)

	return 0;
}

//019_1_2 포인터 배열
int main()
{
	int a[] = { 10, 20, 30, 40, 50 };
	int* p;

	p = a;
	printf("a[0] = %d, a[1] = %d, a[2] = %d\n", a[0], a[1], a[2]);
	printf("p[0] = %d, p[1] = %d, p[2] = %d\n\n", p[0], p[1], p[2]);

	p[0] = 60;
	p[1] = 70;
	p[2] = 80;

	printf("a[0] = %d, a[1] = %d, a[2] = %d\n", a[0], a[1], a[2]);
	printf("p[0] = %d, p[1] = %d, p[2] = %d\n", p[0], p[1], p[2]);
	printf("p[2] = %d\n", p[2] = p[0] + p[1]);

	return 0;
}

//019_2_1 포인터 산술
int main()
{
	int a[] = { 10, 20, 30, 40, 50 };

	printf("a = %u\n", a);
	printf("a + 1 = %u\n", a + 1);
	printf("a = %d\n", *a);
	printf("*(a + 1) = %d\n", *(a + 1));

	//a = &a[0]
	//a + 1 = &a[1] //1 x sizeof(int) = 4 byte 이동
	//a + 2 = &a[2] //2 x sizeof(int) = 8 byte 이동
	//한마디로 a + 1 은 a의 주소에서 int 자료형 4 byte 만큼 이동하라는 것이므로 a[0]에서 a[1]로 이동함

	return 0;
}

//019_2_2 포인터 산술
int main()
{
	int a[] = { 10, 20, 30, 40, 50 };
	int i;

	printf("a 배열의 크기 = %d, a[0]의 크기 = %d\n\n", sizeof(a), sizeof(a[0]));
	//a는 5개의 int형 요소로 구성되어있고, int는 4 byte이므로, sizeof(a)는 20
	//배열의 첫 번째 요소 a[0]의 크기를 byte 단위로 반환, int는 4 byte

	for (i = 0; i < sizeof(a) / sizeof(a[0]); i++) //sizeof(a) / sizeof(a[0]) = 20 / 4 = 5
	{
		printf("(a + %d) = %u, *(a + %d) = %d\n", i, (a + i), i, *(a + i));
	}

	return 0;
}

//019_3 포인터 배열을 이용한 영상처리
#define SIZE 5

void print_image(int image[][SIZE])
{
	int r, c;

	for (r = 0; r < SIZE; r++)
	{
		for (c = 0; c < SIZE; c++)
		{
			printf("%03d", image[r][c]);
		}
		printf("\n");
	}

	printf("\n");
}

void brighten_image(int image[][SIZE])
{
	int r, c;

	int* p;

	p = &image[0][0];

	for (r = 0; r < SIZE; r++)
	{
		for (c = 0; c < SIZE; c++)
		{
			*p += 10;
			p++;
		}
	}
}

int main()
{
	int image[5][5] = {
		{10, 20, 30, 40, 50},
		{10, 20, 30, 40, 50},
		{10, 20, 30, 40, 50},
		{10, 20, 30, 40, 50},
		{10, 20, 30, 40, 50} };

	print_image(image);
	brighten_image(image);
	print_image(image);

	return 0;
}
*/


//018_1 포인터 
/*
int main()
{
	int i = 10;
	double f = 12.3;
	int* pi = NULL; //포인터는 선언할 때 반드시 초기화 해야한다.

	double* pf = NULL; //포인터와 변수의 타입은 일치해야한다.

	pi = &i; //pi는 i의 주소를 할당받고, *pi는 i의 값을 불러옴
	pf = &f;

	printf("%u %u\n", pi, &i);
	printf("%u %u\n", pf, &f);

	return 0;
}

//018_2 포인터 설명 예제
int main()
{
	int i = 3000;
	int* p = NULL; //포인터는 선언할 때 반드시 초기화 해야한다.

	p = &i;

	printf("i = %d\n", i); //i의 값 3000 출력
	printf("&i = %u\n\n", &i); //i의 주소 출력

	printf("*p = %u\n", *p); //p의 포인터, i의 값을 출력
	printf("p = %d\n", p); //p에 i의 주소를 할당했기 떄문에 i의 주소 출력

	return 0;
}

int main()
{
	int x = 10;
	int y = 20;
	int* p = NULL;
	int* q = NULL;

	p = &x;
	q = &y;

	printf("%d\n", *p);
	printf("%u\n\n", p);

	printf("%d\n", *q);
	printf("%u\n\n", q);

	return 0;
}

int main()
{
	int i = 10;
	int* p = NULL;

	p = &i;
	printf("i = %d\n", i);

	*p = 20; //i값을 20으로 바꿈
	printf("i = %d\n", i);

	return 0;
}

//018_3 자료형에 따른 포인터 연산 차이
int main()
{
	char* pc; //자료형 1
	int* pi; //자료형 4
	double* pd; //자료형8

	//캐스팅(형 변환)사용, 10000이라는 메모리 주소를 강제로 사용하기 위해서.
	pc = (char*)10000;
	pi = (int*)10000;
	pd = (double*)10000;

	printf("증가 전 pc = %d, pi = %d, pd = %d\n", pc, pi, pd);

	pc++; //1 증가
	pi++; //4 증가
	pd++; //8 증가

	printf("증가 후 pc = %d, pi = %d, pd = %d\n", pc, pi, pd);

	printf("pc + 2 = %d, pi + 2 = %d, pd + 2 = %d\n", pc + 2, pi + 2, pd + 2);

	return 0;
}

//018_4 간접 참조 연산자, 증감 연산자
int main()
{
	int i = 10;
	int* pi = &i;

	printf("i = %d, pi = %p\n", i, pi);
	(*pi)++;
	printf("i = %d, pi = %p\n", i, pi);
	(*pi)++;
	printf("i = %d, pi = %p\n", i, pi);

	return 0;
}
*/


//017 배열과 함수를 이용한 틱텍토 게임 만들기
/*
int check_win(char board[3][3])
{
	for (int i = 0; i < 3; i++)
	{
		if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][0] != ' ')
		{
			return 1;
		}
	}

	for (int j = 0; j < 3; j++)
	{
		if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[2][j] && board[0][j] != ' ')
		{
			return 1;
		}
	}

	if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[0][0] != ' ')
	{
		return 1;
	}

	if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
	{
		return 1;
	}

	return 0;
}

int main()
{
	char board[3][3];
	int x, y, k, i, turn, count, stop;

	x = 0;
	y = 0;
	k = 0;
	i = 0;
	turn = 0;
	count = 0;
	stop = 0;
	

	for (x = 0; x < 3; x++)
	{
		for (y = 0; y < 3; y++)
		{
			board[x][y] = ' ';
		}
	}

	printf("\'O\'가 선공, \'X\'후공 입니다.\n");
	printf("1_선공, 2_후공 선택해 주십시오: ");
	scanf("%d", &turn);
	printf("\n");

	while (1)
	{
		printf("프로그램을 종료하려면 \'q\'를 입력하시오.\n");
		scanf("%c", &stop);

		printf("\n");

		if (stop != 'q')
		{
			printf("\'보드 현황판\'");
			printf("\n");

			for (k = 0; k < 9; k++)
			{
				for (i = 0; i < 3; i++)
				{
					printf("---l---l---\n");
					printf(" %c l %c l %c\n", board[i][0], board[i][1], board[i][2]);
				}
				printf("---l---l---\n");

				printf("\n");

				printf("당신의 차례입니다. 원하는 좌표를 입력하시오: ");
				scanf("%d %d", &x, &y);
				count++;

				if (board[x][y] == ' ')
				{
					if (count % 2 != 0)
					{
						board[x][y] = 'O';
					}

					else
					{
						board[x][y] = 'X';
					}
				}

				else
				{
					printf("다른 좌표를 입력하십시오.\n");
					count--;
				}
			}
		}

		else
		{
			break;
		}

		if (check_win(board) == 1)
		{
			printf("\n========================\n");
			printf("게임 종료! 플레이어 \'%d\'가 이겼습니다.", turn);
			printf("\n========================\n");

			for (i = 0; i < 3; i++)
			{
				printf("---l---l---\n");
				printf(" %c l %c l %c\n", board[i][0], board[i][1], board[i][2]);
			}
			printf("---l---l---\n");

			break;
		}

		if (count == 9)
		{
			printf("\n========================\n");
			printf("게임 종료! 무승부입니다.");
			printf("\n========================\n");

			break;
		}
	}

	return 0;
}
*/


//016_1 다차원 배열을 이용한 행렬의 표현
//ROWS, COLS는 가로 세로 몇칸씩인지 정하기 위해 사용
/*
int main()
{
	int A[ROWS][COLS] = { {2, 3, 0}, {8, 9, 1}, {7, 0, 5} };

	int B[ROWS][COLS] = { {1, 0, 0}, {1, 0, 0}, {1, 0, 0} };
	 
	int C[ROWS][COLS];

	int r, c;

	for (r = 0; r < ROWS; r++)
	{
		for (c = 0; c < COLS; c++)
		{
			C[r][c] = A[r][c] + B[r][c];  //더미 데이터로 가득한 C배열에 A와 B배열을 더한 값을 넣어줌
			printf("%d", C[r][c]);
		}
		printf("\n");
	}

	return 0;
}

//016_2 다차원 배열 더하기
int sum(int grade[][PRODUCTS])
{
	int y, p;
	int total = 0;

	for (y = 0; y < YEARS; y++)
	{
		for (p = 0; p < PRODUCTS; p++)
		{
			total += grade[y][p];
		}
	}

	return total;
}

int main()
{
	int sales[YEARS][PRODUCTS] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
	int total_sale = 0;

	total_sale = sum(sales);
	printf("총 매출은 %d입니다.\n", total_sale);

	return 0;
}

//016_3 다차원 배열 이미지 변환하기
void display(int image[8][16])
{
	int a, b;

	for (a = 0; a < 8; a++)
	{
		for (b = 0; b < 16; b++)
		{
			if (image[a][b] == 1)
			{
				printf("*");
			}

			else
			{
				printf("-");
			}
		}
		printf("\n");
	}
}

void inverse(int image[8][16])
{
	int c, d;

	for (c = 0; c < 8; c++)
	{
		for (d = 0; d < 16; d++)
		{
			if (image[c][d] == 0)
			{
				printf("*");
			}

			else
			{
				printf("-");
			}
		}
		printf("\n");
	}
}

int main()
{
	int image[8][16] = {
		{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
		{ 1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1 },
		{ 1,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1 },
		{ 1,1,1,0,0,0,1,1,0,0,1,1,1,1,1,1 },
		{ 1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1 },
		{ 1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1 },
		{ 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 } };

	printf("변환 전 이미지\n");
	display(image);

	printf("\n\n변환 후 이미지\n");
	inverse(image);

	return 0;
}
*/


//015 순차 탐색
/*
int main()
{
	int key, i;
	int list[SIZE] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };

	printf("탐색할 값을 입력하시오: ");
	scanf("%d", &key);

	for (i = 0; i < SIZE; i++)
	{
		if (list[i] == key)
		{
			printf("탐색 성공 인덱스 = %d, list[%d] = %d\n", i, i, key);
		}
	}
	printf("탐색 종료\n");

	return 0;
}
*/


//014_1 배열 예제
/*
int main()
{
	int i;
	int scores[5];

	scores[0] = 10;
	scores[1] = 20;
	scores[2] = 30;
	scores[3] = 40;
	scores[4] = 50;

	for (i = 0; i < 5; i++)
	{
		printf("scores[%d] = %d\n", i, scores[i]);
	}

	return 0;
}

int main()
{
	int i;
	int scores[SIZE];

	for (i = 0; i < SIZE; i++)
	{
		scores[i] = rand() % 1000;
	}

	for (i = 0; i < SIZE; i++)
	{
		printf("scores[%d] = %d\n", i, scores[i]);
	}

	return 0;
}

int main()
{
	int scores[STUDENTS];
	int i, average, sum;

	sum = 0;
	average = 0;

	for (i = 0; i < STUDENTS; i++)
	{
		printf("학생들의 성적을 입력하시오: ");
		scanf("%d", &scores[i]);
		sum += scores[i];
	}

	average = sum / STUDENTS;

	printf("\n성적 평균 = %d\n", average);

	return 0;
}

//014_2 배열 초기화 예제
int main()
{
	int scores[5] = { 31, 63 };
	int i;

	for (i = 0; i < 5; i++)
	{
		printf("scores[%d] = %d\n", i, scores[i]);
	}

	return 0;
}

//014_3 배열의 복사
int main()
{
	int a[SIZE] = { 1, 2, 3, 4, 5 };
	int b[SIZE];
	int i;

	for (i = 0; i < SIZE; i++)
	{
		b[i] = a[i];

		printf("a[%d] = %d\t\tb[%d] = %d\n", i, a[i], i, b[i]);
	}

	return 0;
}

//014_4_1 배열_좌석 예약 프로그램
void vo()
{
	printf("\n================================\n");
}

int main()
{
	int user_seats[SIZE] = { 0 };
	int seats[SIZE] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	int i;
	char bocking;
	int choice = 0;

	while (1)
	{
		printf("Enter 입력하여 프로그램 시작\n");

		int c;
		while ((c = getchar() != '\n' && c != EOF));

		printf("\n좌석을 예약하려면 y 아니면 n를 입력하시오: ");
		scanf("%c", &bocking);

		if (bocking == 'y')
		{
			vo();
			for (i = 0; i < SIZE; i++)
			{
				printf(" %d ", seats[i]);
			}
			vo();
			printf("\n원하는 좌석을 적으십시오: ");
			scanf("%d", &choice);

			printf("\n현재 좌석 현황\n");
			for (i = 0; i < SIZE; i++)
			{
				printf("%d ", user_seats[i]);
			}
			printf("\n");

			if (choice >= 1 && choice <= 10)
			{
				if (user_seats[choice - 1] == 1)
				{
					printf("해당 좌석 %d번은 이미 예약 되었습니다.\n", choice);
				}

				else
				{
					user_seats[choice - 1] = 1;
					printf("좌석 %d번 예약이 완료되었습니다.\n\n", choice);
				}
			}

			else
			{
				printf("좌석은 1번부터 10번까지 있습니다.\n\n");
			}
		}

		else if (bocking == 'n')
		{
			printf("프로그램을 종료합니다.\n");
			break;
		}

		else
		{
			printf("\'y\'또는 \'n\'만 입력하시오.\n\n");
		}
	}

	return 0;
}

//014_4_2 배열_좌석 선택 프로그램
int main()
{
	char bocking;
	int seats[SIZE] = { 0 };
	int choice = 0;
	int i;

	while (1)
	{
		printf("좌석을 예약하시겠습니까? (y 또는 n): ");
		bocking = getchar();

		if (bocking == 'y')
		{
			while (1)
			{
				printf("-----------------------------------\n");
				printf("1 2 3 4 5 6 7 8 9 10\n");
				printf("-----------------------------------\n");

				for (i = 0; i < SIZE; i++)
				{
					printf("%d ", seats[i]);
				}

				printf("\n");

				printf("몇 번째 좌석을 예약하시겠습니까? ");
				scanf("%d", &choice);
				printf("\n");

				i = choice - 1;

				if (i > 0 || i <= 10)
				{
					if (seats[i] == 0)
					{
						printf("예약이 완료되었습니다.\n");

						seats[i] = 1;
					}

					else
					{
						printf("이미 예약된 자리입니다.\n");
					}
				}

				else if (i <= 0 || i > 10)
				{
					printf("1부터 10사이를 입력하시오.\n");
				}

				else
				{
					printf("에러가 발생했습니다.\n\n");
					break;
				}

				printf("\n");
			}
		}

		else
		{
			break;
		}
	}

	return 0;
}

//014_5 배열_선택 정렬
int main()
{
	int list[SIZE] = { 3, 2, 9, 7, 1, 4, 8, 0, 6, 5 };
	int i, j, temp, least;

	for (i = 0; i < SIZE; i++)
	{
		least = i;

		for (j = i + 1; j < SIZE; j++)
		{
			if (list[j] < list[least])
			{
				least = j;
			}
		}

		temp = list[i];
		list[i] = list[least];
		list[least] = temp;
	}

	printf("정렬된 배열\n");

	for (i = 0; i < SIZE; i++)
	{
		printf("%d ", list[i]);
	}

	printf("\n");

	return 0;
}
*/


//013 지금까지 공부한 문법 전부 활용
/*
char user_id;
int user_password;

void create_account()
{
	printf("Enter 입력하여 프로그램을 시작\n");

	while (getchar() != '\n');

	printf("\n=== 계정 생성 ===\n");
	printf("사용할 아이디를 입력하시오(문자 한 개 입력): ");
	user_id = getchar();

	while (getchar() != '\n');

	printf("사용할 비밀번호 4자리 수를 입력하시오: ");
	scanf("%d", &user_password);

	while (!((user_password >= 0 && user_password <= 9999)))
	{
		printf("비밀번호는 4자리 정수만 가능합니다. 다시 입력: ");
		scanf("%d", &user_password);
	}

	printf("\n계정 생성 완료\n\n");
	printf("아이디: %c, 비밀번호: %04d\n", user_id, user_password);
	printf("====================\n");
}

int login_attempt()
{
	char input_id;
	int input_password;
	int attempt_count = 0;

	printf("\n=== 계정 로그인 ===\n");

	while (attempt_count < 3)
	{
		while (getchar() != '\n');

		printf("아이디를 입력하시오: ");
		input_id = getchar();

		printf("비밀번호를 입력하시오: ");
		scanf("%d", &input_password);

		if (input_id == user_id && input_password == user_password)
		{
			printf("로그인 성공\n");
			return 1;
		}

		else
		{
			attempt_count++;
			printf("아이디나 비밀번호가 일치하지 않습니다. (시도 횟수: %d/3)\n", attempt_count);
		}
	}

	printf("로그인 3회 실패, 프로그램을 종료합니다.\n");

	return 0;
}

void save(int amount)
{
	static long balance = 0;

	if (amount >= 0)
	{
		printf("\t\t%d\t\t\t\t%ld\n", amount, balance + amount);
	}

	else
	{
		printf("\t\t\t\t%d\t\t%ld\n", -amount, balance + amount);
	}

	balance += amount;
}

void interface()
{
	printf("\n=====================================\n");
	printf("거래금액\t입금\t출금\t잔고\n");
	printf("\n=====================================\n");
}

int main()
{
	int amount = 0;
	int scan_result;

	create_account();

	if (!login_attempt())
	{
		return 0;
	}

	interface();

	printf("거래 금액을 입력하십시오: ");
	scan_result = scanf("%d", &amount);

	if (scan_result != 1)
	{
		printf("숫자를 입력해주십시오.\n");
	}

	save(amount);

	while (1)
	{
		printf("\n다음 거래 금액을 입력하십시오(종료: 0)");
		scan_result = scanf("%d", &amount);

		if (amount == 0)
		{
			printf("거래를 종료합니다.\n");
			break;
		}

		else if (scan_result != 1)
		{
			printf("숫자를 입력해주십시오.\n");

			int c;
			while ((c = getchar()) != '\n' && c != EOF);
		}

		save(amount);
	}

	return 0;
}
*/


//012 저장 유형 지정자 auto, static, register
//auto는 지역 변수의 기본 저장 클래스이고, 호출 될 때 마다 메모리에 새로 생성되고 0으로 초기화 된다.
//static은 호출 되는것과 관계 없이 프로그램의 전체 실행 기간 동안 존재한다.
//register는 변수를 메모리가 아니라 레지스터에 저장, 읽는 속도가 빠름, 사용 개수 제한
/*
void sub()
{
	int auto_count = 0;

	static int static_count = 0;

	register int i;

	int sum = 0;

	for (i = 0; i < 100; i++)
	{
		sum += 1;
	}

	auto_count++;
	static_count++;

	printf("auto_count = %d\n", auto_count);
	printf("static_count = %d\n", static_count);
	printf("%d\n", sum);
}

int main()
{
	int i;

	for (i = 0; i < 3; i++)
	{
		sub();
	}

	return 0;
}
*/


//011 전역 변수 사용
//전역 변수는 사용을 권장하지 않음(스파게티 코드: 전역 변수들로 인해 구조가 꼬인 코드 가 될 수 있음)
/*
void f(); //main함수 밑에 void f함수를 쓰기 위해 main함수 위에서 먼저 선언함

int i; //i를 사용하는 함수들 위에 먼저 선언을 함으로써 i를 사용하는 함수 안에서 선언을 안해도 됨

int main()
{
	for (i = 0; i < 5; i++)
	{
		f();
	}

	return 0;
}

void f()
{
	for (i = 0; i < 10; i++)
	{
		printf("#");
	}
}
*/


//010_1 함수_다른 함수에서 별 문자 받아오기
/*
void print_stars()
{
	int i;

	i = 0;

	for (i = 0; i <= 15; i++)
	{
		printf("*");
	}
}

int main()
{
	print_stars();
	printf("\nHello World!\n");
	print_stars();

	return 0;
}

//010_2 함수_두 수 비교하기
int max(int a, int b)
{
	if (a > b)
	{
		return a;
	}

	else
	{
		return b;
	}
}

int main()
{
	int a, b, value;

	a, b, value = 0;

	printf("정수 두개를 입력하시오: ");
	scanf("%d %d", &a, &b);
	max(a, b);
	value = max(a, b);

	if (a == b)
	{
		printf("두 수의 값은 같습니다.\n");
	}

	else
	{
		printf("두 수 중 큰 값은 %d입니다.\n", value);
	}

	return 0;
}

//010_3 함수_두 수를 입력받고 더하기
int get_integer()
{
	int value;

	printf("정수를 입력하시오: ");
	scanf("%d", &value);

	return value;
}

int add(int a, int b)
{
	return a + b;
}

int main()
{
	int a = get_integer();
	int b = get_integer();

	int sum = add(a, b);
	printf("두 수의 합은 %d입니다.\n", sum);

	return 0;
}

//010_4 함수_원하는 만큼 입력 받고 합산하여 출력하기
int sum()
{
	int add = 0;
	int x = 0;

	printf("--- 정수 합산 프로그램 ---\n");
	printf("0을 입력하면 합산이 종료됩니다.\n");
	printf("--------------------------\n");

	while (1)
	{
		printf("정수를 입력하시오: ");
		scanf("%d", &x);

		if (x == 0)
		{
			break;
		}

		add += x;
	}

	return add;
}

int main()
{
	int total;

	total = 0;

	total = sum();

	printf("입력한 정수의 총 합은 %d입니다.\n", total);

	return 0;
}

//010_5 함수_팩토리얼 출력
int factorial(int n)
{
	int result, i;
	i = 0;
	result = 1;

	for (i = 1; i <= n; i++)
	{
		result *= i;
	}

	return result;
}

int main()
{
	int total = 0;
	int n = 0;

	printf("원하는 팩토리얼의 값을 입력하시오: ");
	scanf("%d", &n);

	total = factorial(n);

	printf("%d!의 값은 %d입니다.\n", n, total);

	return 0;
}

010_6 함수_온도변환기
void stars()
{
	for (int i = 1; i <= 40; i++)
	{
		printf("ㅁ");
	}
	printf("\n");
}

void menu()
{
	stars();
	printf("\'c\' 섭씨온도에서 화씨온도로 변환\n");
	printf("\'f\' 화씨온도에서 섭씨온도로 변환\n");
	printf("\'q\' 종료\n");
	stars();
}

double c_to_f(double c_temp)
{
	return 9.0 / 5.0 * c_temp + 32;
}

double f_to_c(double f_temp)
{
	return (f_temp - 32.0) * 5.0 / 9.0;
}

int main()
{
	char choice;
	double temp;

	while (1)
	{
		menu();
		printf("메뉴에서 선택하시오: ");
		choice = getchar();
		printf("\n");

		if (choice == 'q')
		{
			break;
		}

		else if (choice == 'c')
		{
			printf("섭씨온도: ");
			scanf("%lf", &temp);
			printf("화씨온도: %lf\n\n", c_to_f(temp));
		}

		else
		{
			printf("화씨온도: ");
			scanf("%lf", &temp);
			printf("섭씨온도: %lf\n\n", f_to_c(temp));
		}
		getchar();
	}

	return 0;
}

010_7 함수_소수 판별
int prime(int n)
{
	int result = 0;

	if (n <= 1)
	{
		return 0;
	}

	for (int i = 2; i < n; i++)
	{
		if (n % i == 0)
		{
			return 0;
		}
	}

	return 1;
}

int main()
{
	int n;

	n = 0;

	printf("정수를 입력하시오: ");
	scanf("%d", &n);

	if (prime(n) == 0)
	{
		printf("%d는 소수가 아닙니다.\n", n);
	}

	else
	{
		printf("%d는 소수입니다.\n", n);
	}

	return 0;
}
*/


//009_1 반목문 for, while, do-while
/*
int main()
{
	int n = 0;

	printf("=====================\n");
	printf(" n    n제곱\n");
	printf("=====================\n");

	n = 1;

	for (n = 0; n <= 10; n++)
	{
		printf("%5d %5d\n", n, n * n);
	}

	do
	{
		printf("%5d %5d\n", n, n * n);
		n++;
	} while (n <= 10);



	while (n <= 10)
	{
		printf("%5d %5d\n", n, n * n);
		n++;
	}


	return 0;
}


int main()
{
	int i, n, sum = 0;

	printf("정수를 입력하시오: ");
	scanf("%d", &n);

	for (i = 1; i <= n; i++)
	{
		sum += i;
	}

	printf("1부터 %d까지의 합은 %d입니다.\n", n, sum);

	return 0;
}


int main()
{
	int i, n, sum = 0;

	printf("정수를 입력하시오: ");
	scanf("%d", &n);

	i = 1;

	do
	{
		sum += i;
		i++;
	} while (i <= n);

	printf("1부터 %d까지의 합은 %d입니다.\n", n, sum);

	return 0;
}


{
	int i, n, sum = 0;

	printf("정수를 입력하시오: ");
	scanf("%d", &n);

	i = 1;

	while (i <= n)
	{
		sum = i + sum;
		i++;
	}

	printf("1부터 %d까지의 합은 %d입니다.\n", n, sum);


	return 0;
}


int main()
{
	int i, n, sum = 0;

	printf("정수를 입력하시오: ");
	scanf("%d", &n);

	i = 0;

	while (i <= n)
	{
		sum += i;
		i += 2;
	}

	do
	{
		sum += i;
		i += 2;
	} while (i <= n);

	for (i = 0; i <= n; i += 2)
	{
		sum += i;
	}

	printf("1부터 %d까지의 짝수의 합은 %d입니다.\n", n, sum);

	return 0;
}


int main()
{
	int a, n, sum, i = 0;

	printf("횟수를 입력하시오: ");
	scanf("%d", &a);

	i = 1;
	sum = 0;

	while (i <= a)
	{
		printf("값을 입력하시오: ");
		scanf("%d", &n);
		sum += n;
		i++;
	}

	do
	{
		printf("값을 입력하시오: ");
		scanf("%d", &n);
		sum += n;
		i++;
	}while(i <= a);

	for (i = 1; i <= a; i++)
	{
		printf("값을 입력하시오: ");
		scanf("%d", &n);
		sum += n;
	}

	printf("합계는 %d입니다.\n", sum);

	return 0;
}


int main()
{
	int i, score, sum;
	float average = 0;

	printf("종료하려면 음수를 입력하시오.\n");

	i = 0;
	sum = 0;
	score = 0;
	average = 0;

	while (score >= 0)
	{
		printf("성적을 입력하시오: ");
		scanf("%d", &score);
		sum += score;
		i++;
	}

	sum -= score;
	i--;
	average = sum / i;

	printf("성적의 평균은 %f입니다.\n", average);

	return 0;
}


int main()
{
	int i = 0;
	do
	{
		printf("1---새로만들기\n");
		printf("2---파일열기\n");
		printf("3---파일닫기\n");
		printf("하나를 선택하시오: ");
		scanf("%d", &i);
		printf("\n");

		if (i < 1 || i > 3)
		{
			printf("1부터 3까지의 숫자를 입력하시오.\n");
			printf("\n");
		}

	} while (i >= 1 || i <= 3);

	return 0;
}


int main()
{
	int i, n = 0;

	printf("정수를 입력하시오: ");
	scanf("%d", &n);

	printf("===================\n");
	printf("  i    i의 세제곱\n");
	printf("===================\n");

	for (i = 1; i <= n; i++)
	{
		printf("%3d %4d\n", i, i * i * i);

	}

	return 0;
}


int main()
{
	int x, y= 0;

	for (x = 0; x <= 10; x++)
	{
		for (y = 0; y <= 10; y++)
		{
			printf("*");
		}
		printf("\n");
	}

	return 0;
}

int main()
{
	int x, y = 0;

	for (x = 0; x <= 5; x++)
	{
		for (y = 0; y <= x; y++)
			printf("*");
		printf("\n");
	}

	return 0;
}

//009_2 continue
int main()
{
	int i;
	for (i = 0; i <= 10; i++)
	{
		if (i % 3 != 0)
		{
			printf("%-3d", i);

			continue;
		}
	}

	return 0;
}

*/
