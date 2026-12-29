#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_WORD_LEN 100
#define MAX_MEAN_LEN 100

typedef struct Word
{
    char eng[MAX_WORD_LEN];
    char kor[MAX_MEAN_LEN];
} Word;
typedef Word Element;
typedef struct LinkedNode
{
    Element data;
    struct LinkedNode* link;
} Node;

Node* head;

void init_list() { head = NULL; }
int is_empty() { return head == NULL; }

Node* get_entry(int pos)
{
    Node* n = head;

    for (int i = 0; i < pos; i++, n = n->link)
    {
        if (n == NULL) break;
    }
    return n;
}

int size()
{
    Node* p;
    int count = 0;

    for (p = head; p != NULL; p = p->link)
    {
        count++;
    }

    return count;
}

//특정 위치 단어 교체 - pos번째 노드의 data를 val로 변경
void replace(int pos, Element val)
{
    Node* node = get_entry(pos);

    if (node != NULL)
    {
        node->data = val;
    }
}

//노드 삽입 보조 함수 - prev 다음 위치에 n을 연결
void insert_next(Node* prev, Node* n)
{
    n->link = prev->link;
    prev->link = n;
}

//특정 위치에 단어 삽입 - pos번째 위치에 새 노드 생성 후 삽입
void insert(int pos, Element val)
{
    Node* new_node, * prev;
    new_node = (Node*)malloc(sizeof(Node));
    new_node->data = val;
    new_node->link = NULL;

    if (pos == 0)
    {
        new_node->link = head;
        head = new_node;
    }

    else
    {
        prev = get_entry(pos - 1);
        if (prev != NULL)
        {
            insert_next(prev, new_node);
        }
    }
}

//특정 위치 단어 삭제 - pos번째 노드를 제거하고 메모리 해제
void delete(int pos)
{
    Node* prev, * n;

    if (pos == 0 && head != NULL)
    {
        n = head;
        head = head->link;

        free(n);
    }
    else
    {
        prev = get_entry(pos - 1);

        if (prev != NULL && prev->link != NULL)
        {
            n = prev->link;
            prev->link = n->link;

            free(n);
        }
    }
}

//리스트 전체 삭제
void clear_list()
{
    while (!is_empty())
    {
        delete(0);
    }
}

//완전 일치 단어 찾기
void find_word(char* keyword)
{
    Node* p;
    int i = 0;
    int found = 0;

    for (p = head; p != NULL; p = p->link, i++)
    {
        if (strcmp(p->data.eng, keyword) == 0)
        {
            printf("\t[%d번] %s: %s\n", i, p->data.eng, p->data.kor);
            found = 1;
        }
    }

    if (!found)
    {
        printf("\t'%s' 단어를 찾을 수 없습니다.\n", keyword);
    }
}

// =========================================================
// [추가 기능 1] 부분 검색
// strstr()을 이용해 keyword가 포함된 단어를 모두 찾아 출력
// 예) "uni" 검색 시 university, uniform 등 모두 출력
// =========================================================
void find_word_partial(char* keyword)
{
    Node* p;
    int i = 0;
    int found = 0;

    for (p = head; p != NULL; p = p->link, i++)
    {
        // strstr: keyword가 eng 안에 포함되면 주소 반환, 없으면 NULL
        if (strstr(p->data.eng, keyword) != NULL)
        {
            printf("\t[%d번] %s: %s\n", i, p->data.eng, p->data.kor);

            found = 1;
        }
    }

    if (!found)
    {
        printf("\t'%s'를 포함한 단어를 찾을 수 없습니다.\n", keyword);
    }
}

// =========================================================
// [추가 기능 2] 알파벳순 정렬 (*버블 정렬)
// strcmp로 알파벳 순서 비교 후 data만 swap
// *버블 정렬: 인접한 노드끼리 비교하며 알파벳순으로 정렬
// =========================================================
void sort_list()
{
    Node* p, * q;
    Element temp;
    int swapped;

    if (is_empty())
    {
        printf("\t단어장이 비어있습니다.\n");
        return;
    }

    do
    {
        swapped = 0;

        for (p = head; p->link != NULL; p = p->link)
        {
            q = p->link;
            //strcmp: p가 q보다 알파벳 순서가 뒤면 swap
            if (strcmp(p->data.eng, q->data.eng) > 0)
            {
                temp = p->data;
                p->data = q->data;
                q->data = temp;
                swapped = 1;
            }
        }
    } while (swapped); //swap이 한 번도 없으면 정렬 완료
    printf("\t알파벳순으로 정렬 완료\n");
}

void display(FILE* fp)
{
    int i = 0;
    Node* p;

    for (p = head; p != NULL; p = p->link, i++)
    {
        fprintf(stderr, "%3d: ", i);
        fprintf(fp, "%-20s %s\n", p->data.eng, p->data.kor);
    }
}

void my_fflush() { while (getchar() != '\n'); }

int main()
{
    printf("\n\n데이터구조 개인레포트 - @영어 단어장 관리 프로그램@ 20230822_김민철\n\n");

    char command;
    int pos;
    Word word;
    FILE* fp;

    init_list();

    do
    {
        // [추가 기능 메뉴] b-부분검색, o-정렬 추가
        printf("\n[메뉴] i-입력, d-삭제, r-변경, p-출력, f-단어찾기, b-부분검색, o-정렬, l-파일읽기, s-저장, q-종료 => ");
        command = getchar();
        switch (command)
        {
        case 'i':
            printf("\t입력할 번호: ");
            scanf("%d", &pos);
            my_fflush();

            printf("\t영어 단어: ");
            fgets(word.eng, MAX_WORD_LEN, stdin);
            word.eng[strcspn(word.eng, "\n")] = 0;

            printf("\t한글 뜻: ");
            fgets(word.kor, MAX_MEAN_LEN, stdin);
            word.kor[strcspn(word.kor, "\n")] = 0;

            insert(pos, word);

            break;

        case 'd':
            printf("\t삭제할 번호: ");
            scanf("%d", &pos);
            delete(pos);

            printf("\t%d번 삭제 완료\n", pos);

            break;

        case 'r':
            printf("\t변경할 번호: ");
            scanf("%d", &pos);
            my_fflush();

            printf("\t영어 단어: ");
            fgets(word.eng, MAX_WORD_LEN, stdin);
            word.eng[strcspn(word.eng, "\n")] = 0;

            printf("\t한글 뜻: ");
            fgets(word.kor, MAX_MEAN_LEN, stdin);
            word.kor[strcspn(word.kor, "\n")] = 0;

            replace(pos, word);

            break;

        case 'f':
            my_fflush();

            printf("\t찾을 단어: ");
            char keyword[MAX_WORD_LEN];
            fgets(keyword, MAX_WORD_LEN, stdin);

            keyword[strcspn(keyword, "\n")] = 0;
            find_word(keyword);

            break;

            // =================================
            // [추가 기능 1] b: 부분 검색
            // =================================
        case 'b':
            my_fflush();

            printf("\t부분 검색할 키워드: ");
            char partial[MAX_WORD_LEN];
            fgets(partial, MAX_WORD_LEN, stdin);

            partial[strcspn(partial, "\n")] = 0;
            find_word_partial(partial);

            break;
            // =================================
            // [추가 기능 2] o: 알파벳순 정렬
            // =================================
        case 'o':
            sort_list();
            display(stdout);

            break;

        case 'l':
            fp = fopen("words.txt", "r");

            if (fp != NULL)
            {
                while (fscanf(fp, "%s %s", word.eng, word.kor) == 2)
                {
                    insert(size(), word);
                }
                fclose(fp);

                printf("\t파일 읽기 완료\n");
            }

            else
            {
                printf("\t파일을 열 수 없습니다.\n");
            }

            break;

        case 's':
            fp = fopen("words.txt", "w");

            if (fp != NULL)
            {
                display(fp);
                fclose(fp);

                printf("\twords.txt 저장 완료\n");
            }

            break;

        case 'p':
            if (is_empty())
            {
                printf("\t단어장이 비어있습니다.\n");
            }

            else
            {
                display(stdout);
            }

            break;

        case 'q':
            clear_list();
            printf("\t종료합니다.\n");

            break;
        }
        my_fflush();

    } while (command != 'q');

    return 0;
}
