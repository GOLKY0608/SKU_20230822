#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
void clearBuffer(void)
{
    while (getchar() != '\n');   //버퍼비우기
}

int search_file() //빈 파일 검색
{
    static char file_name[100] = { NULL, };
    char person_information[1000] = { 0, };
    char clear_sentence[10000] = { 0, };
    int i = 0;

    for (i = 48; i < 53; i++)
    {
        char file_num[2] = { (char)i ,0 };
        strcat(file_name, "text");
        strcat(file_name, file_num);
        strcat(file_name, ".txt");

        FILE* fp = fopen(file_name, "r");
        fgets(person_information, sizeof(person_information), fp);
        fclose(fp);

        if (strcmp(person_information, clear_sentence) == 0)
            break;

        strcpy(file_name, clear_sentence);
        strcpy(person_information, clear_sentence);
    }
    strcpy(person_information, clear_sentence);
    strcpy(file_name, clear_sentence);

    i -= 48;

    return i;
}

int searching_person()  //사람 찾기
{
    int i = 0;
    char search_name[100] = { 0, };
    char search_ID[100] = { 0, };
    char file[10000] = { 0 , };
    char file_name[10000] = { 0, };

    char search_name_perfect[10000] = { 0, };
    char search_ID_perfect[10000] = { 0, };

    //찾아야할 사람 정보 입력받기
    printf("이름과 학번을 입력해주세요.\n");
    clearBuffer();
    printf("이름:");
    scanf("%s", search_name);
    clearBuffer();
    printf("학번:");
    scanf("%s", search_ID);
    printf("Enter키를 눌러주세요.\n");
    clearBuffer();
    system("cls");

    while (1)
    {
        char file_num[2] = { (char)(i + 48), };
        char clear_sentence[10000] = { 0, };

        strcat(file_name, "text");
        strcat(file_name, file_num);
        strcat(file_name, ".txt");

        FILE* fp = fopen(file_name, "r");
        fread(file, 10000, 1, fp);
        fclose(fp);

        //초성만 쳐도 탐색이 가능해지기에 정보와 이름을 연결하는 기능
        strcat(search_name_perfect, "이름: ");
        strcat(search_name_perfect, search_name);
        strcat(search_name_perfect, "\n");

        strcat(search_ID_perfect, "학번: ");
        strcat(search_ID_perfect, search_ID);
        strcat(search_ID_perfect, "\n");

        //맞는지 안맞는지 검색하는 기능
        if (strstr(file, search_name_perfect) && strstr(file, search_ID_perfect))
        {
            printf("%s", file);
            strcpy(file_name, clear_sentence);
            strcpy(file, clear_sentence);
            break;
        }

        else if (i == 4)
        {
            printf("파일을 찾지 못했습니다.\n");
            strcpy(file_name, clear_sentence);
            strcpy(file, clear_sentence);
            break;
        }
        //file 변수안에 값이 들어가있기에 값 삭제
        strcpy(file, clear_sentence);
        strcpy(file_name, clear_sentence);

        i++;
    }
    return (int)i;
}

char* cat_info(char information[], char str[]) //항목과 값을 이어주는 함수
{
    static char person_information[10000] = { 0, };
    char clear_sentence[10000] = { 0, };
    strcpy(person_information, clear_sentence);

    strcat(person_information, str);
    strcat(person_information, information);
    strcat(person_information, "\n");

    return person_information;
}

void main_program(int neworold)
{
    int num = 0;   //목록 선택 값
    int count = 0;   //반복횟수 저장

    char count_file[100] = { 0, }; //반복문에서의 FILE
    char person_information[10000] = { 0, };
    char information[100] = { 0, };
    char clear_sentence[10000] = { 0, };
    char answer = 0;
    char file_name[100] = { NULL, };

    if (neworold == 0)   //만약 새로 만들었다면 파일 모두 초기화
        for (int i = 48; i < 53; i++)
        {
            char file_num[2] = { (char)i ,0 };
            strcat(file_name, "text");
            strcat(file_name, file_num);
            strcat(file_name, ".txt");
            FILE* fp = fopen(file_name, "w");
            fclose(fp);
            strcpy(file_name, clear_sentence);
        }
    while (1)
    {
        system("cls");

        //목록 선택
        for (int i = 0; i < 20; i++)
            printf("=");
        printf("\n");
        printf("1. 추가\n2. 출력\n3. 수정\n4. 삭제\n5. 종료\n");
        for (int i = 0; i < 20; i++)
            printf("=");
        printf("\n");

        printf("정수값을 입력하시오 : ");
        scanf("%d", &num);

        Sleep(1000);
        system("cls");

        //추가를 골랐을때
        if (num == 1)
        {
            int search_file_result = search_file();
            char search_file_function[2] = { (char)(search_file_result + 48), 0 };  //배열로 바꾸기
            strcat(count_file, "text");
            strcat(count_file, search_file_function);
            strcat(count_file, ".txt");

            if (search_file_result == 5)
                printf("더 이상 저장할 수 있는 자리가 없습니다.\n");   //5개 이상으로 추가하려고 할때 출력

            // 입력받기
            else
            {

printf("===========================================\n");
                strcat(person_information,
"===========================================\n");

                printf("이름: ");
                scanf("%s", information);
                strcat(person_information, cat_info(information, "이름: "));

                clearBuffer();
                printf("학교: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "학교: "));

                clearBuffer();
                printf("학과: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "학과: "));

                clearBuffer();
                printf("학번: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "학번: "));

                clearBuffer();
                printf("이메일: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "이메일: "));

                clearBuffer();
                printf("전화번호: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "전화번호: "));

                clearBuffer();
                printf("혈액형: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "혈액형: "));
                clearBuffer();
                printf("국적: ");
                scanf("%[^\n]s", information);
                strcat(person_information, cat_info(information, "국적: "));

printf("===========================================\n");

                strcat(person_information,
"===================================");
                FILE* fp = fopen(count_file, "w");
                fputs(person_information, fp);
                fclose(fp);
                printf("저장이 완료되었습니다.\n");

                strcpy(count_file, clear_sentence);
                strcpy(person_information, clear_sentence);
                strcpy(information, clear_sentence);
            }
            Sleep(2000);
        }
        else if (num == 2)
        {
            searching_person();
            Sleep(10000);
        }
        else if (num == 3)
        {
            int i = searching_person();  //찾은 파일 번호 받아오기
            if (i == 5)
            {
                printf("삭제를 종료합니다.\n");
                Sleep(5000);
            }
            else
            {
                printf("\n이 파일이 맞습니까?(y or n)");
                scanf("%c", &answer);
                Sleep(2000);
                system("cls");
                if (answer == 'y')
                {

printf("===========================================\n");
                    //파일 다시 입력받기 위에 1번 내용과 거의 동일할 예정
                    printf("이름: ");
                    scanf("%s", information);
                    strcat(person_information, cat_info(information, "이름: "));

                    clearBuffer();
                    printf("학교: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "학교: "));

                    clearBuffer();
                    printf("학과: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "학과: "));

                    clearBuffer();
                    printf("학번: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "학번: "));

                    clearBuffer();
                    printf("이메일: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "이메일: "));

                    clearBuffer();
                    printf("전화번호: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "전화번호: "));

                    clearBuffer();
                    printf("혈액형: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "혈액형: "));

                    clearBuffer();
                    printf("국적: ");
                    scanf("%[^\n]s", information);
                    strcat(person_information, cat_info(information, "국적: "));


printf("===========================================\n");

                    char search_file_function[2] = { (char)(i + 48), 0 };
                    strcat(count_file, "text");
                    strcat(count_file, search_file_function);
                    strcat(count_file, ".txt");
                    FILE* fp = fopen(count_file, "w");
                    fputs(person_information, fp);
                    fclose(fp);
                    printf("수정이 완료되었습니다.\n");

                    strcpy(count_file, clear_sentence);
                    strcpy(person_information, clear_sentence);
                    strcpy(information, clear_sentence);
                }
                Sleep(2000);
            }
        }
        else if (num == 4)
        {
            int i = searching_person();
            if (i == 5)
            {
                printf("삭제를 종료합니다.\n");
                Sleep(5000);
            }
            else
            {
                printf("\n이 파일이 맞습니까?(y or n)");
                scanf("%c", &answer);
                if (answer == 'y')
                {
                    char search_file_function[2] = { (char)(i + 48), 0 };
                    strcat(count_file, "text");
                    strcat(count_file, search_file_function);
                    strcat(count_file, ".txt");
                    FILE* fp = fopen(count_file, "w");
                    fclose(fp);
                    printf("파일이 삭제되었습니다.\n");
                    strcpy(count_file, clear_sentence);
                    Sleep(5000);
                }
                else
                {
                    printf("삭제를 취소합니다.\n");
                    Sleep(5000);
                }
            }
        }
        else if (num == 5)
        {
            //프로그램 종료 코드 아마도 break로 예상
            printf("프로그램을 종료하겠습니다.\n");
            break;
        }
    }
}

int main()
{
    char password[100] = { 0, };  //실제 비밀번호
    char get_password[100] = { 0, };  //입력 비밀번호
    char hint[100] = { 0, };    //힌트
    char answer;    //처음인지 아닌지 구분
    int select = 0;     //목록선택
    printf("처음이십니까?(y or n)"); //파일을 덮어 씌울지 아니면 새로 만들지 결정
    scanf("%c", &answer);
    int neworold = 0;  //새로운 아이디인지 아닌지 판단 저장 변수
    if (answer == 'y')
    {
        neworold = 0;
        clearBuffer();
        printf("비밀번호를 설정하십시오 : ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0'; //password 입력받을때 띄어쓰기등을 삭제
        FILE* fp = fopen("password.txt", "w");  //password.txt를 있다면 초기화, 없다면 만들어서 불러옴
        fputs(password, fp);     //password.txt에 값 넣기
        fclose(fp);     //파일닫기
        printf("비밀번호를 까먹었을시 나올 힌트를 말하십시오(30자 이내) : ");
        fgets(hint, sizeof(hint), stdin);
        hint[strcspn(hint, "\n")] = '\0'; //hint 입력받을때 띄어쓰기, 줄바꿈을 삭제
        fp = fopen("hint.txt", "w");    //hint.txt를 있다면 초기화, 없다면 만들어서 불러옴
        fputs(hint, fp);   //hint.txt에 값 넣기
        fclose(fp);    //파일닫기
        printf("비밀번호가 설정되었습니다.\n");
    }
    else
        neworold = 1;
    while (1)
    {
        system("cls"); //화면 지우기
        printf(" _____________________\n|       목록 선택     |\n|   1.비밀번호 입력   |\n|   2.비밀번호 찾기   |\n _____________________\n");
        printf("번호를 입력하십시오 : ");
        scanf("%d", &select);
        if (select == 1)
        {
            clearBuffer();
            printf("비밀번호를 입력하십시오 : ");
            fgets(get_password, sizeof(get_password), stdin);    //hint 입력받을때 띄어쓰기, 줄바꿈을 삭제, stdin == 키보드 입력
            get_password[strcspn(get_password, "\n")] = '\0';
            break;
        }
        FILE* fp = fopen("hint.txt", "r");
        fgets(hint, sizeof(hint), fp);
        printf("%s\n", hint);
        fclose(fp);
        Sleep(3000); //3초동안 코드 실행 지연
    }
    FILE* fp = fopen("password.txt", "r");
    fgets(password, sizeof(password), fp);
    fclose(fp);
    if (strcmp(password, get_password) == 0)
    {
        printf("프로그램을 실행합니다.\n");
        main_program(neworold);
    }
    else
    {
        printf("비밀번호가 틀렸습니다.\n프로그램을 종료합니다.");
    }
    return 0;
}
