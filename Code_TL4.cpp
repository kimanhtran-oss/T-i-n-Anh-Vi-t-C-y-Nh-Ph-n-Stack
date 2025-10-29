#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Word {
    char english[50];
    char type[20];
    char meaning[100];
    char example[100];
    int favorite;
} Word;

typedef struct TNODE {
    Word data;
    struct TNODE *left, *right;
} TNODE, *TREE;

typedef struct StackNode {
    char tu[50];
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
} Stack;

void initStack(Stack *s) {
    s->top = NULL;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, char *tu) {
    StackNode *newNode = (StackNode*)malloc(sizeof(StackNode));
    strcpy(newNode->tu, tu);
    newNode->next = s->top;
    s->top = newNode;
}
void xemLichSu(Stack *s, int n) {
    if (isEmpty(s)) {
        printf("Chua co lich su tra tu.\n");
        return;
    }
    printf("\n=== LICH SU TRA TU ===\n");
    StackNode *p = s->top;
    int count = 0;
    while (p != NULL && count < n) {
        printf("%d. %s\n", count + 1, p->tu);
        p = p->next;
        count++;
    }
}

// KHAI BAO NGUYEN MAU HAM 
void khoiTao(TREE *T);
TNODE* taoNut(Word w);
int ThemNut(TREE *T, Word w);
void inorder(TREE T);
void inorderKhung(TREE *T);
TNODE* timMin(TNODE *T);
TNODE* xoaNode(TNODE *T, char *key);
void xoaTu(TREE *T);

TNODE* timKiem(TREE T, char *key);
void goiY(TREE T, char *key, int *count);
void suaTu(TREE T);

void danhDauYeuThich(TNODE *T, char *tu);
void hienThiYeuThich(TNODE *T);

int demTong(TREE T);
void demTheoLoai(TREE T, int *noun, int *verb, int *adj, int *adv);
void timTuDaiNhatNganNhat(TREE T, Word *maxW, Word *minW);
int chieuCao(TREE T);

void hocTuMoiNgay(TREE T, int *count, int total, int index);

void ghiFileDeQuy(TREE T, FILE *f);
void luuFile(TREE T, const char *filename);
void docFile(TREE *T, const char *filename);



// HAM KHOI TAO 
void khoiTao(TREE *T) {
    *T = NULL;
}

// HAM TAO NUT MOI 
TNODE* taoNut(Word w) {
    TNODE *p = (TNODE*)malloc(sizeof(TNODE));
    p->data = w;
    p->left = p->right = NULL;
    return p;
}


/// HAM TIM KIEM TU
TNODE* timKiem(TREE T, char *key) {
    if (T == NULL) return NULL;
    int cmp = strcmp(key, T->data.english);
    if (cmp == 0) return T;
    if (cmp < 0) return timKiem(T->left, key);
    return timKiem(T->right, key);
}


/// HAM THEM NUT (BST)
int ThemNut(TREE *T, Word w) {
    if (*T == NULL) {
        *T = taoNut(w);
        return 1;
    }
    if (strcmp(w.english, (*T)->data.english) < 0)
        return ThemNut(&(*T)->left, w);
    else if (strcmp(w.english, (*T)->data.english) > 0)
        return ThemNut(&(*T)->right, w);
    else
        return 0; // tu da ton tai
}


/// HAM XOA TU
TNODE* timMin(TNODE *T) {
    while (T->left != NULL)
        T = T->left;
    return T;
}

TNODE* xoaNode(TNODE *T, char *key) {
    if (T == NULL) return NULL;

    int cmp = strcmp(key, T->data.english);
    if (cmp < 0)
        T->left = xoaNode(T->left, key);
    else if (cmp > 0)
        T->right = xoaNode(T->right, key);
    else {
        if (T->left == NULL) {
            TNODE *tmp = T->right;
            free(T);
            return tmp;
        } else if (T->right == NULL) {
            TNODE *tmp = T->left;
            free(T);
            return tmp;
        } else {
            TNODE *minRight = timMin(T->right);
            T->data = minRight->data;
            T->right = xoaNode(T->right, minRight->data.english);
        }
    }
    return T;
}

void xoaTu(TREE *T) {
    char key[50];
    printf("Nhap tu can xoa: ");
    gets(key);

    TNODE *p = timKiem(*T, key);

    if (p == NULL) {
        printf("Khong tim thay tu '%s'.\n", key);
        return;
    }

    *T = xoaNode(*T, key);
    printf(" Da xoa tu '%s' khoi tu dien.\n", key);
}


/// HAM SUA TU DIEN
void suaTu(TREE T) {
    char key[50];
    printf("Nhap tu can sua: ");
    gets(key);

    TNODE *p = timKiem(T, key);
    if (p == NULL) {
        printf("Khong tim thay tu '%s'.\n", key);
        return;
    }

    printf("\nTim thay tu: %s (%s): %s\nVi du: %s\n",
           p->data.english, p->data.type,
           p->data.meaning, p->data.example);

    printf("\n--- Nhap thong tin moi ---\n");
    printf("Loai tu moi: ");
    gets(p->data.type);
    printf("Nghia moi: ");
    gets(p->data.meaning);
    printf("Vi du moi: ");
    gets(p->data.example);

    printf("\n Da sua thong tin tu '%s' thanh cong!\n", p->data.english);
}

/// HAM DUYET CAY IN ORDER, IN
void inorder(TREE T) {
    if (T != NULL) {
        inorder(T->left);
        printf("%s (%s): %s\nVi du: %s\n%s\n\n",
               T->data.english, T->data.type,
               T->data.meaning, T->data.example,
               T->data.favorite ? "[YEU THICH]" : "");
        inorder(T->right);
    }
}

void inorderKhung(TNODE *T, int isRoot){
    if (T == NULL) return;
    if (isRoot) {
        printf("+-----------------+--------+--------------------------------+\n");
        printf("| %-15s | %-6s | %-30s |\n", "English", "Type", "Meaning");
        printf("+-----------------+--------+--------------------------------+\n");
    }

    inorderKhung(T->left, 0);

    printf("| %-15s | %-6s | %-30s |\n",
           T->data.english, T->data.type, T->data.meaning);

    inorderKhung(T->right, 0);
    if (isRoot) {
        printf("+-----------------+--------+--------------------------------+\n");
    }
}


/// HAM DO DO GIONG NHAU CUA 2 CHUOI
int doGiongChuoi(char *a, char *b) {
    int lenA = strlen(a);
    int lenB = strlen(b);
    int count = 0;
    for (int i = 0; i < lenA && i < lenB; i++) {
        if (a[i] == b[i])
            count++;
        else
            break;
    }
    return count;
}


/// HAM GOI Y KHI TRA SAI
void goiY(TREE T, char *key, int *count) {
    if (T == NULL || *count >= 5) return;

    goiY(T->left, key, count);
    if (strstr(T->data.english, key) != NULL ||
        strncmp(T->data.english, key, strlen(key)) == 0 ||
        doGiongChuoi(T->data.english, key) >= strlen(key) - 1) {
        printf("- %s\n", T->data.english);
        (*count)++;
    }

    goiY(T->right, key, count);
}




/// THONG KE TU DIEN
// Dem tong
int demTong(TREE T) {
    if (T == NULL) return 0;
    return 1 + demTong(T->left) + demTong(T->right);
}

// Dem so tu theo loai (noun, verb, adj, adv)
void demTheoLoai(TREE T, int *noun, int *verb, int *adj, int *adv) {
    if (T == NULL) return;
    demTheoLoai(T->left, noun, verb, adj, adv);

    if (strcmp(T->data.type, "noun") == 0)
        (*noun)++;
    else if (strcmp(T->data.type, "verb") == 0)
        (*verb)++;
    else if (strcmp(T->data.type, "adj") == 0)
        (*adj)++;
    else if (strcmp(T->data.type, "adv") == 0)
        (*adv)++;

    demTheoLoai(T->right, noun, verb, adj, adv);
}

// Tim tu dai nhat / ngan nhat
void timTuDaiNhatNganNhat(TREE T, Word *maxW, Word *minW) {
    if (T == NULL) return;
    timTuDaiNhatNganNhat(T->left, maxW, minW);

    if (strlen(T->data.english) > strlen(maxW->english))
        *maxW = T->data;
    if (strlen(T->data.english) < strlen(minW->english))
        *minW = T->data;

    timTuDaiNhatNganNhat(T->right, maxW, minW);
}

// Tinh chieu cao cua cay BST
int chieuCao(TREE T) {
    if (T == NULL) return 0;
    int left = chieuCao(T->left);
    int right = chieuCao(T->right);
    return (left > right ? left : right) + 1;
}

/// HAM TAO DANH SACH TU DIEN YEU THICH
void danhDauYeuThich(TNODE *T, char *tu) {
    if (T == NULL) return;
    int cmp = strcmp(tu, T->data.english);
    if (cmp == 0) {
        T->data.favorite = !T->data.favorite;
        printf("Tu '%s' da duoc %s yeu thich!\n",
               T->data.english,
               T->data.favorite ? "danh dau la" : "bo danh dau khoi");
    } else if (cmp < 0) {
        danhDauYeuThich(T->left, tu);
    } else {
        danhDauYeuThich(T->right, tu);
    }
}

void hienThiYeuThich(TNODE *T) {
    if (T == NULL) return;
    hienThiYeuThich(T->left);
    if (T->data.favorite == 1) {
        printf("%-15s (%s) - %s\n", T->data.english, T->data.type, T->data.meaning);
    }
    hienThiYeuThich(T->right);
}


///  HOC TU DIEN
void hocTuMoiNgay(TREE T, int *count, int total, int index) {
    if (T == NULL) return;
    hocTuMoiNgay(T->left, count, total, index);
    (*count)++;
    if (*count == index) {
        printf("\n=== TU VUNG HOM NAY ===\n%s (%s): %s\nVi du: %s\n",
               T->data.english, T->data.type,
               T->data.meaning, T->data.example);
    }
    hocTuMoiNgay(T->right, count, total, index);
}

/// LAM VIEC VOI FILE
void ghiFileDeQuy(TREE T, FILE *f) {
    if (T == NULL) return;
    ghiFileDeQuy(T->left, f);
    fprintf(f, "%s;%s;%s;%s;%d\n",
            T->data.english, T->data.type,
            T->data.meaning, T->data.example, T->data.favorite);
    ghiFileDeQuy(T->right, f);
}

void luuFile(TREE T, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Khong mo duoc file de ghi.\n");
        return;
    }
    ghiFileDeQuy(T, f);
    fclose(f);
}

void docFile(TREE *T, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Khong mo duoc file %s\n", filename);
        return;
    }

    Word w;
    while (fscanf(f, "%[^;];%[^;];%[^;];%[^;];%d\n",
                  w.english, w.type, w.meaning, w.example, &w.favorite) == 5) {
        ThemNut(T, w);
    }

    fclose(f);
}




/// HAM MAIN
int main() {
    TREE T;
    Stack history;
	initStack(&history);

    khoiTao(&T);
    srand(time(NULL));

    // Doc du lieu tu file
    docFile(&T, "dictionary.txt");

    // Hoc tu ngau nhien 
    int total = demTong(T);
    if (total > 0) {
        int dem = 0;
        int index = rand() % total + 1;
        hocTuMoiNgay(T, &dem, total, index);
    }

    int chon;
    char key[50], prefix[50];
    while (1) {
        printf("\n===== TU DIEN ANH - VIET =====\n");
        printf("1. Tra tu\n");
        printf("2. Them tu moi\n");
        printf("3. Xoa tu\n");
        printf("4. Sua thong tin tu\n");
        printf("5. In toan bo tu dien\n");
        printf("6. Tim kiem gan dung (bat dau bang...)\n");
        printf("7. Thong ke tu dien\n");
        printf("8. Danh dau tu yeu thich\n");
        printf("9. Xem lich su tra tu\n");
        printf("0. Thoat\n");
        printf("-------------------------------\n");
        printf("Chon: ");
        scanf("%d", &chon);
        getchar();

        if (chon == 0) {
            luuFile(T, "dictionary.txt");
            printf("Da luu tu dien. Tam biet.\n");
            break;
        }

        switch (chon) {
        case 1: {
		    printf("Nhap tu can tra: ");
		    gets(key);
		
		    push(&history, key);
		
		    TNODE *res = timKiem(T, key);
		    if (res)
		        printf("%s (%s): %s\nVi du: %s\n",
		               res->data.english, res->data.type,
		               res->data.meaning, res->data.example);
		    else {
		        printf("Khong tim thay tu '%s'. Co the ban muon tim:\n", key);
		        int count = 0;
		        goiY(T, key, &count);
		        if (count == 0)
		            printf("(Khong co goi y phu hop)\n");
		    }
		    break;
		}

        case 2: {
            Word w;
            printf("Nhap tu tieng Anh: ");
            gets(w.english);
            printf("Loai tu: ");
            gets(w.type);
            printf("Nghia: ");
            gets(w.meaning);
            printf("Vi du: ");
            gets(w.example);
            w.favorite = 0;
            if (ThemNut(&T, w))
                printf("Da them tu moi.\n");
            else
                printf("Tu da ton tai.\n");
            break;
        }
        case 3:
    		xoaTu(&T);
    		break;

        case 4:
    		suaTu(T);
    		break;

        case 5:
            printf("\n===== TOAN BO TU DIEN =====\n");
            inorderKhung(T, 1);
            break;
        case 6:
		{
		    int count = 0;
		    printf("Nhap chu bat dau hoac gan dung: ");
		    gets(prefix);
		    goiY(T, prefix, &count);
		    if (count == 0)
		        printf("(Khong co ket qua gan dung)\n");
		    break;
		}


		case 7: {
		    printf("\n==================== THONG KE TU DIEN =======================\n");
		
		    int tong = demTong(T);
		    printf("Tong so tu: %d\n", tong);
		
		    int noun = 0, verb = 0, adj = 0, adv = 0;
		    demTheoLoai(T, &noun, &verb, &adj, &adv);
		    printf(" - So danh tu (noun): %d\n", noun);
		    printf(" - So dong tu (verb): %d\n", verb);
		    printf(" - So tinh tu (adj): %d\n", adj);
		    printf(" - So trang tu (adv): %d\n", adv);
		
		    Word maxW = {"", "", "", "", 0};
		    Word minW = {"", "", "", "", 0};
		    if (T != NULL) {
		        maxW = minW = T->data;
		        timTuDaiNhatNganNhat(T, &maxW, &minW);
		        printf("Tu dai nhat: %s (%d ky tu)\n", maxW.english, (int)strlen(maxW.english));
		        printf("Tu ngan nhat: %s (%d ky tu)\n", minW.english, (int)strlen(minW.english));
		    }
		
		    printf("Chieu cao cay BST: %d\n", chieuCao(T));
		    break;
		}

        case 8: {
		    int luaChon;
		    printf("1. Danh dau/Bo danh dau tu yeu thich\n");
		    printf("2. Xem danh sach tu yeu thich\n");
		    printf("Chon: ");
		    scanf("%d", &luaChon);
		    getchar();
		
		    if (luaChon == 1) {
		        char tu[50];
		        printf("Nhap tu muon danh dau/bo danh dau: ");
		        gets(tu);
		        danhDauYeuThich(T, tu);
		        luuFile(T, "dictionary.txt");
		    } else if (luaChon == 2) {
		        printf("\n=== DANH SACH TU YEU THICH ===\n");
		        hienThiYeuThich(T);
		    }
		    break;
		}
		case 9:
            xemLichSu(&history, 10); 
            break;
        }

    } 
    
    return 0;
}



