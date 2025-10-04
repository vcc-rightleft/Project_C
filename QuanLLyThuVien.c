#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define GUEST 100

struct Date {
    int month, day, year;
};

struct Book {
    char BookId[10];
    char title[100];
    char author[20];
    int quantity;
    int price;
    struct Date publication;
};

struct Borrowed {
    char bookId[10];
    int qty;
};

struct member {
    char memberId[10];
    char name[20];
    char phone[12];
    char status[10];
    int borrowedCount;
    struct Borrowed borrowedBooks[10];
};

struct Book library[MAX] = {
    {"1", "Lap Trinh C", "Nguyen Van A", 5, 100000, {1, 1, 2020}},
    {"2", "Cau Truc Du Lieu", "Tran Van B", 3, 120000, {10, 5, 2021}},
    {"3", "He Dieu Hanh", "Le Thi C", 4, 150000, {20, 9, 2022}}
};
int bookCount = 3;

struct member user[GUEST] = {
    {"1", "Nguyen Van D", "0123456789", "Open", 0},
    {"2", "Tran Thi E", "0987654321", "Open", 0},
    {"3", "Le Van F", "0112233445", "Locked", 0}
};
int memberCount = 3;

void menuRole() {
    printf("***Library Management System Using C***\n"
           "                                              \n"
           "              CHOOSE YOUR ROLE                  \n"
           "==============================================\n"
           "[1] Library.\n"
           "[2] Admin.\n"
           "[0] Exit the Program.\n"
           "==============================================\n"
           "Enter The Choice: ");
}

void menu() {
    system("cls");
    printf("***Library Management System Using C***\n"
           "\n"
           "                     MENU\n"
           "=============================================\n"
           "[1] Add book.\n"
           "[2] Show book.\n"
           "[3] Update book.\n"
           "[4] Delete book.\n"
           "[5] Sort book.\n"
           "[6] Search book.\n"
           "[0] Exit.\n"
           "==============================================\n"
           "Enter The Choice: ");
}

void menuMember() {
    system("cls");
    printf("***Library Management System Using C***\n"
           "\n"
           "                     MENU\n"
           "=============================================\n"
           "[1] Add Member.\n"
           "[2] Show Member.\n"
           "[3] Update Member.\n"
           "[4] Search Member.\n"
           "[5] Member Status.\n"
           "[6] Borrow Book.\n"
           "[7] Return Book.\n"
           "[0] Exit.\n"
           "==============================================\n"
           "Enter The Choice: ");
}

void trim(char *str) {
    if (!str || !*str) return;
    int i = 0;
    while (isspace((unsigned char)str[i])) {
        i++;
    }
    if (i > 0) {
        int j = 0;
        while (str[i] != '\0') {
            str[j++] = str[i++];
        }
        str[j] = '\0';
    }
    i = strlen(str) - 1;
    while (i >= 0 && isspace((unsigned char)str[i])) {
        str[i--] = '\0';
    }
}

int adminLogin() {
    char username[30], password[30];
    char correctUser[] = "admin";
    char correctPass[] = "123456";

    while (1) {
        system("cls");
        printf("***Library Management System Using C***\n"
               "LOGIN\n"
               "============================================\n");
        printf("UserName: ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';
        printf("Password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(username, correctUser) == 0 && strcmp(password, correctPass) == 0) {
            printf("Login successful!!!\n");
            return 1;
        } else {
            printf("Incorrect username or password!\n");
            printf("Enter 0 to exit or any number to try again: ");
            int retry;
            scanf("%d", &retry);
            getchar();
            if (retry == 0) {
                printf("Exiting the program!\n");
                return 0;
            }
        }
    }
}

void Add_member() {
    system("cls");
    if (memberCount >= GUEST) {
        printf("Member limit reached!\n");
        goto end;
    }

    struct member newMember = {0};
    strcpy(newMember.status, "Open");
    newMember.borrowedCount = 0;
    for (int i = 0; i < 10; i++) {
        strcpy(newMember.borrowedBooks[i].bookId, "");
        newMember.borrowedBooks[i].qty = 0;
    }

    do {
        printf("Enter Member Name: ");
        fgets(newMember.name, sizeof(newMember.name), stdin);
        newMember.name[strcspn(newMember.name, "\n")] = '\0';
        trim(newMember.name);
        if (strlen(newMember.name) == 0) {
            printf("Name cannot be blank!\n");
            continue;
        }
        int validName = 1;
        for (int i = 0; i < strlen(newMember.name); i++) {
            if (isdigit((unsigned char)newMember.name[i])) {
                validName = 0;
                break;
            }
        }
        if (!validName) {
            printf("Name cannot contain numbers!\n");
            continue;
        }
        break;
    } while (1);

    do {
        printf("Enter phone number (10 digits, starting with 0): ");
        fgets(newMember.phone, sizeof(newMember.phone), stdin);
        newMember.phone[strcspn(newMember.phone, "\n")] = '\0';
        trim(newMember.phone);
        if (strlen(newMember.phone) != 10 || newMember.phone[0] != '0') {
            printf("Phone number must be 10 digits and start with 0!\n");
            continue;
        }
        int valid = 1;
        for (int i = 0; i < 10; i++) {
            if (!isdigit((unsigned char)newMember.phone[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Phone number must contain digits only!\n");
            continue;
        }
        int duplicate = 0;
        for (int i = 0; i < memberCount; i++) {
            if (strcmp(newMember.phone, user[i].phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("Phone number already exists!\n");
            continue;
        }
        break;
    } while (1);

    sprintf(newMember.memberId, "%d", memberCount + 1);
    user[memberCount++] = newMember;
    printf("\nAdded member successfully!!!\n");

end:
    printf("\nPress Enter to return...");
    getchar();
}

void Add_book() {
    system("cls");
    if (bookCount >= MAX) {
        printf("The library is full, cannot add books!\n");
        goto end;
    }

    struct Book newBook = {0};

    do {
        printf("Enter book title (no more than 100 characters): ");
        fgets(newBook.title, sizeof(newBook.title), stdin);
        newBook.title[strcspn(newBook.title, "\n")] = '\0';
        trim(newBook.title);
        if (strlen(newBook.title) == 0) {
            printf("Title cannot be blank!\n");
            continue;
        }
        if (strlen(newBook.title) >= 100) {
            printf("Title exceeds 100 characters!\n");
            continue;
        }
        int duplicate = 0;
        for (int i = 0; i < bookCount; i++) {
            if (strcasecmp(newBook.title, library[i].title) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("The book title already exists!\n");
            continue;
        }
        break;
    } while (1);

    do {
        printf("Enter author: ");
        fgets(newBook.author, sizeof(newBook.author), stdin);
        newBook.author[strcspn(newBook.author, "\n")] = '\0';
        trim(newBook.author);
        if (strlen(newBook.author) == 0) {
            printf("Author cannot be blank!\n");
            continue;
        }
        break;
    } while (1);

    do {
        char buffer[50];
        printf("Enter quantity (not to exceed 1,000): ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        trim(buffer);
        if (strlen(buffer) == 0) {
            printf("Quantity cannot be blank!\n");
            continue;
        }
        int valid = 1;
        for (int i = 0; i < strlen(buffer); i++) {
            if (!isdigit((unsigned char)buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Quantity must contain numbers only!\n");
            continue;
        }
        int val = atoi(buffer);
        if (val <= 0) {
            printf("Quantity must be greater than 0!\n");
            continue;
        }
        if (val > 1000) {
            printf("Quantity must not exceed 1,000!\n");
            continue;
        }
        newBook.quantity = val;
        break;
    } while (1);

    do {
        char buffer[50];
        printf("Enter book price: ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        trim(buffer);
        if (strlen(buffer) == 0) {
            printf("Price cannot be blank!\n");
            continue;
        }
        int valid = 1;
        for (int i = 0; i < strlen(buffer); i++) {
            if (!isdigit((unsigned char)buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Price must contain numbers only!\n");
            continue;
        }
        int val = atoi(buffer);
        if (val <= 0) {
            printf("Price must be greater than 0!\n");
            continue;
        }
        newBook.price = val;
        break;
    } while (1);

    do {
        char buffer[20];
        printf("Enter the publication date (Day/Month/Year): ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        trim(buffer);
        int day, month, year;
        if (sscanf(buffer, "%d/%d/%d", &day, &month, &year) != 3) {
            printf("Invalid format! Please use Day/Month/Year.\n");
            continue;
        }
        if (year < 1454) {
            printf("Invalid year! Publication year must be >= 1454.\n");
            continue;
        }
        if (month < 1 || month > 12) {
            printf("Invalid month!\n");
            continue;
        }
        int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
            daysInMonth[2] = 29;
        }
        if (day < 1 || day > daysInMonth[month]) {
            printf("Invalid day for the given month/year!\n");
            continue;
        }
        newBook.publication.day = day;
        newBook.publication.month = month;
        newBook.publication.year = year;
        break;
    } while (1);

    sprintf(newBook.BookId, "%d", bookCount + 1);
    library[bookCount++] = newBook;
    printf("\nAdded book successfully!!!\n");

end:
    printf("\nPress Enter to return...");
    getchar();
}

void Show_books() {
    system("cls");
    if (bookCount == 0) {
        printf("There are no books in the library yet!\n");
    } else {
        printf("================================ LIST OF BOOKS ==============================================\n");
        printf("%-5s | %-25s | %-20s | %-5s | %-7s | %-10s\n",
               "ID", "Book Title", "Author", "Qty", "Price", "Pub Date");
        printf("----------------------------------------------------------------------------------------------\n");
        for (int i = 0; i < bookCount; i++) {
            printf("%-5s | %-25s | %-20s | %-5d | %-7d | %02d/%02d/%04d\n",
                   library[i].BookId, library[i].title, library[i].author,
                   library[i].quantity, library[i].price,
                   library[i].publication.day, library[i].publication.month, library[i].publication.year);
        }
        printf("=============================================================================================\n");
    }
    printf("\nPress Enter to return...");
    getchar();
}

void show_member() {
    system("cls");
    if (memberCount == 0) {
        printf("No members yet!\n");
    } else {
        printf("================================ MEMBER LIST =============================\n");
        printf("%-5s | %-35s | %-30s | %-15s\n",
               "ID", "Member Name", "Phone Number", "Status");
        printf("------------------------------------------------------------------------------------\n");
        for (int i = 0; i < memberCount; i++) {
            printf("%-5s | %-35s | %-30s | %-15s\n",
                   user[i].memberId, user[i].name, user[i].phone, user[i].status);
        }
        printf("=================================================================================\n");
    }
    printf("\nPress Enter to return...");
    getchar();
}

void Update_member() {
    system("cls");
    if (memberCount == 0) {
        printf("No members yet!\n");
        goto end;
    }
    char updateMemberId[10];
    printf("Enter the member ID you want to edit: ");
    fgets(updateMemberId, sizeof(updateMemberId), stdin);
    updateMemberId[strcspn(updateMemberId, "\n")] = '\0';
    trim(updateMemberId);

    int found = 0;
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(user[i].memberId, updateMemberId) == 0) {
            found = 1;
            printf("Current information:\n");
            printf("%-5s | %-35s | %-30s | %-15s\n",
                   user[i].memberId, user[i].name, user[i].phone, user[i].status);
            char buffer[100];
            printf("Enter new member name (Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                strcpy(user[i].name, buffer);
            }
            printf("Enter new phone number (Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                strcpy(user[i].phone, buffer);
            }
            printf("Member updated successfully!!!\n");
            break;
        }
    }
    if (!found) {
        printf("No member found with ID: %s\n", updateMemberId);
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

void Update_book() {
    system("cls");
    if (bookCount == 0) {
        printf("There are no books in the library yet!\n");
        goto end;
    }
    char upBookid[10];
    printf("Enter the book ID you want to edit: ");
    fgets(upBookid, sizeof(upBookid), stdin);
    upBookid[strcspn(upBookid, "\n")] = '\0';
    trim(upBookid);

    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(library[i].BookId, upBookid) == 0) {
            found = 1;
            printf("Current information:\n");
            printf("%-5s | %-25s | %-20s | %-5d | %-7d | %02d/%02d/%04d\n",
                   library[i].BookId, library[i].title, library[i].author,
                   library[i].quantity, library[i].price,
                   library[i].publication.day, library[i].publication.month, library[i].publication.year);

            char buffer[100];
            printf("Enter new book title (Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                strcpy(library[i].title, buffer);
            }

            printf("Enter new author (Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                strcpy(library[i].author, buffer);
            }

            printf("Enter new quantity (Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                library[i].quantity = atoi(buffer);
            }

            printf("Enter new book price (Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                library[i].price = atoi(buffer);
            }

            printf("Enter new publication date (Day/Month/Year, Press Enter to keep the same): ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            if (strlen(buffer) > 0) {
                sscanf(buffer, "%d/%d/%d",
                       &library[i].publication.day,
                       &library[i].publication.month,
                       &library[i].publication.year);
            }

            printf("Book updated successfully!\n");
            break;
        }
    }
    if (!found) {
        printf("No book found with ID: %s\n", upBookid);
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

void Delete_book() {
    system("cls");
    if (bookCount == 0) {
        printf("There are no books in the library yet!\n");
        goto end;
    }
    Show_books();

    char delBookid[10];
    printf("Enter the book ID you want to delete: ");
    fgets(delBookid, sizeof(delBookid), stdin);
    delBookid[strcspn(delBookid, "\n")] = '\0';
    trim(delBookid);

    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(library[i].BookId, delBookid) == 0) {
            found = 1;
            int choicedel;
            do {
                printf("--------------------------------------------\n");
                printf("[1] Confirm deletion\n");
                printf("[0] Cancel\n");
                printf("Enter your choice: ");
                scanf("%d", &choicedel);
                getchar();
                if (choicedel == 1) {
                    for (int j = i; j < bookCount - 1; j++) {
                        library[j] = library[j + 1];
                    }
                    bookCount--;
                    printf("Book deleted successfully!!!\n");
                    break;
                } else if (choicedel == 0) {
                    printf("Deletion canceled.\n");
                    break;
                } else {
                    printf("Invalid choice, please try again!\n");
                }
            } while (1);
            break;
        }
    }
    if (!found) {
        printf("No book found with ID: %s\n", delBookid);
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

void sortBooks(int type) {
    system("cls");
    if (bookCount == 0) {
        printf("There are no books in the library yet!\n");
        return;
    }
    if (type == 1 || type == 2) { // Title sort
        for (int i = 0; i < bookCount - 1; i++) {
            for (int j = 0; j < bookCount - i - 1; j++) {
                int cmp = strcmp(library[j].title, library[j + 1].title);
                if ((type == 1 && cmp > 0) || (type == 2 && cmp < 0)) {
                    struct Book temp = library[j];
                    library[j] = library[j + 1];
                    library[j + 1] = temp;
                }
            }
        }
        printf("Sorted successfully by title (%s)!\n", type == 1 ? "A-Z" : "Z-A");
    } else { // Price sort
        for (int i = 0; i < bookCount - 1; i++) {
            for (int j = 0; j < bookCount - i - 1; j++) {
                if ((type == 3 && library[j].price > library[j + 1].price) ||
                    (type == 4 && library[j].price < library[j + 1].price)) {
                    struct Book temp = library[j];
                    library[j] = library[j + 1];
                    library[j + 1] = temp;
                }
            }
        }
        printf("Sorted successfully by price (%s)!\n", type == 3 ? "ascending" : "descending");
    }
    Show_books();
}

void searchBook() {
    system("cls");
    if (bookCount == 0) {
        printf("There are no books in the library yet!\n");
        goto end;
    }
    char search[50];
    printf("Enter the book title or author to search: ");
    fgets(search, sizeof(search), stdin);
    search[strcspn(search, "\n")] = '\0';
    trim(search);
    strlwr(search);

    int flag = 0;
    for (int i = 0; i < bookCount; i++) {
        char titleLower[100], authorLower[20];
        strcpy(titleLower, library[i].title);
        strcpy(authorLower, library[i].author);
        strlwr(titleLower);
        strlwr(authorLower);
        if (strstr(titleLower, search) != NULL || strstr(authorLower, search) != NULL) {
            if (!flag) {
                printf("================ Books Found ================\n");
                printf("%-5s | %-25s | %-20s | %-5s | %-7s | %-10s\n",
                       "ID", "Book Title", "Author", "Qty", "Price", "Pub Date");
                printf("----------------------------------------------------------------------------------------------\n");
            }
            printf("%-5s | %-25s | %-20s | %-5d | %-7d | %02d/%02d/%04d\n",
                   library[i].BookId, library[i].title, library[i].author,
                   library[i].quantity, library[i].price,
                   library[i].publication.day, library[i].publication.month, library[i].publication.year);
            flag = 1;
        }
    }
    if (!flag) {
        printf("No books found with keyword: %s\n", search);
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

void searchName() {
    system("cls");
    if (memberCount == 0) {
        printf("No members yet!\n");
        goto end;
    }
    char search[50];
    printf("Enter the member name to search: ");
    fgets(search, sizeof(search), stdin);
    search[strcspn(search, "\n")] = '\0';
    trim(search);
    strlwr(search);

    int flag = 0;
    for (int i = 0; i < memberCount; i++) {
        char nameLower[20];
        strcpy(nameLower, user[i].name);
        strlwr(nameLower);
        if (strstr(nameLower, search) != NULL) {
            if (!flag) {
                printf("================ Member Information Found ================\n");
                printf("%-5s | %-35s | %-30s | %-15s\n",
                       "ID", "Member Name", "Phone Number", "Status");
                printf("------------------------------------------------------------------------------------\n");
            }
            printf("%-5s | %-35s | %-30s | %-15s\n",
                   user[i].memberId, user[i].name, user[i].phone, user[i].status);
            flag = 1;
        }
    }
    if (!flag) {
        printf("No member found with name: %s\n", search);
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

void status_Member() {
    system("cls");
    if (memberCount == 0) {
        printf("No members yet!\n");
        goto end;
    }
    char statusMemberId[10];
    printf("Enter the member ID: ");
    fgets(statusMemberId, sizeof(statusMemberId), stdin);
    statusMemberId[strcspn(statusMemberId, "\n")] = '\0';
    trim(statusMemberId);

    int found = 0;
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(user[i].memberId, statusMemberId) == 0) {
            found = 1;
            if (strcmp(user[i].status, "Open") == 0) {
                strcpy(user[i].status, "Locked");
                printf("Account has been locked!\n");
            } else {
                strcpy(user[i].status, "Open");
                printf("Account has been unlocked!\n");
            }
            break;
        }
    }
    if (!found) {
        printf("No member found with ID: %s\n", statusMemberId);
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

void Borrow_book() {
    system("cls");
    char memId[10], bookId[10];
    printf("Enter member ID: ");
    fgets(memId, sizeof(memId), stdin);
    memId[strcspn(memId, "\n")] = '\0';
    trim(memId);

    int memberIndex = -1;
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(user[i].memberId, memId) == 0) {
            memberIndex = i;
            break;
        }
    }
    if (memberIndex == -1) {
        printf("Member not found!\n");
        goto end;
    }

    if (strcmp(user[memberIndex].status, "Locked") == 0) {
        printf("Account is locked, cannot borrow books!\n");
        goto end;
    }

    if (user[memberIndex].borrowedCount >= 10) {
        printf("Maximum 10 different book types!\n");
        goto end;
    }

    printf("Enter book ID: ");
    fgets(bookId, sizeof(bookId), stdin);
    bookId[strcspn(bookId, "\n")] = '\0';
    trim(bookId);

    int bookIndex = -1;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(library[i].BookId, bookId) == 0) {
            bookIndex = i;
            break;
        }
    }
    if (bookIndex == -1 || library[bookIndex].quantity <= 0) {
        printf("Book not found or out of stock!\n");
        goto end;
    }

    int soLuong;
    char buffer[10];
    printf("Enter quantity to borrow (max %d): ", library[bookIndex].quantity);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    trim(buffer);
    soLuong = atoi(buffer);
    if (soLuong <= 0 || soLuong > library[bookIndex].quantity) {
        printf("Invalid quantity!\n");
        goto end;
    }

    library[bookIndex].quantity -= soLuong;

    int existingIndex = -1;
    for (int k = 0; k < user[memberIndex].borrowedCount; k++) {
        if (strcmp(user[memberIndex].borrowedBooks[k].bookId, bookId) == 0) {
            existingIndex = k;
            break;
        }
    }

    if (existingIndex != -1) {
        user[memberIndex].borrowedBooks[existingIndex].qty += soLuong;
    } else {
        strcpy(user[memberIndex].borrowedBooks[user[memberIndex].borrowedCount].bookId, bookId);
        user[memberIndex].borrowedBooks[user[memberIndex].borrowedCount].qty = soLuong;
        user[memberIndex].borrowedCount++;
    }

    printf("Borrowed successfully! %d copies of %s\n", soLuong, library[bookIndex].title);

end:
    printf("\nPress Enter to return...");
    getchar();
}

void re_book() {
    system("cls");
    char memId[10], bookId[10];
    printf("Enter member ID: ");
    fgets(memId, sizeof(memId), stdin);
    memId[strcspn(memId, "\n")] = '\0';
    trim(memId);

    int memberIndex = -1;
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(user[i].memberId, memId) == 0) {
            memberIndex = i;
            break;
        }
    }
    if (memberIndex == -1) {
        printf("Member not found!\n");
        goto end;
    }
    if (user[memberIndex].borrowedCount == 0) {
        printf("This member has not borrowed any books!\n");
        goto end;
    }

    printf("List of borrowed books:\n");
    printf("%-5s | %-25s | %-20s | %-10s\n", "ID", "Book Title", "Author", "Quantity");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < user[memberIndex].borrowedCount; i++) {
        char *bookIdTemp = user[memberIndex].borrowedBooks[i].bookId;
        int qty = user[memberIndex].borrowedBooks[i].qty;
        for (int j = 0; j < bookCount; j++) {
            if (strcmp(bookIdTemp, library[j].BookId) == 0) {
                printf("%-5s | %-25s | %-20s | %-10d\n",
                       bookIdTemp, library[j].title, library[j].author, qty);
                break;
            }
        }
    }
    printf("===============================================================\n");

    printf("Enter the book ID to return: ");
    fgets(bookId, sizeof(bookId), stdin);
    bookId[strcspn(bookId, "\n")] = '\0';
    trim(bookId);

    int found = 0;
    for (int i = 0; i < user[memberIndex].borrowedCount; i++) {
        if (strcmp(user[memberIndex].borrowedBooks[i].bookId, bookId) == 0) {
            found = 1;
            char buffer[10];
            printf("Enter the quantity to return: ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            trim(buffer);
            int soLuongTra = atoi(buffer);
            if (soLuongTra <= 0 || soLuongTra > user[memberIndex].borrowedBooks[i].qty) {
                printf("Invalid quantity!\n");
                goto end;
            }
            for (int j = 0; j < bookCount; j++) {
                if (strcmp(library[j].BookId, bookId) == 0) {
                    library[j].quantity += soLuongTra;
                    break;
                }
            }
            user[memberIndex].borrowedBooks[i].qty -= soLuongTra;
            if (user[memberIndex].borrowedBooks[i].qty == 0) {
                for (int k = i; k < user[memberIndex].borrowedCount - 1; k++) {
                    user[memberIndex].borrowedBooks[k] = user[memberIndex].borrowedBooks[k + 1];
                }
                user[memberIndex].borrowedCount--;
            }
            printf("Book returned successfully!\n");
            break;
        }
    }
    if (!found) {
        printf("Book not found in the borrowed list!\n");
    }

end:
    printf("\nPress Enter to return...");
    getchar();
}

int main() {
    int choice0, choice;

    while (1) {
        if (adminLogin() == 0) {
            return 0;
        }

        do {
            system("cls");
            menuRole();
            scanf("%d", &choice0);
            getchar();
            switch (choice0) {
                case 1:
                    do {
                        menu();
                        scanf("%d", &choice);
                        getchar();
                        switch (choice) {
                            case 1:
                                Add_book();
                                break;
                            case 2:
                                Show_books();
                                break;
                            case 3:
                                Update_book();
                                break;
                            case 4:
                                Delete_book();
                                break;
                            case 5:
                                int choicesetup;
                                do {
                                    system("cls");
                                    printf("[1] Sort A-Z.\n"
                                           "[2] Sort Z-A.\n"
                                           "[3] Sort by price (ascending).\n"
                                           "[4] Sort by price (descending).\n"
                                           "[0] Exit.\n"
                                           "Enter your choice: ");
                                    scanf("%d", &choicesetup);
                                    getchar();
                                    if (choicesetup >= 1 && choicesetup <= 4) {
                                        sortBooks(choicesetup);
                                    } else if (choicesetup == 0) {
                                        break;
                                    } else {
                                        printf("Invalid input!!!\n");
                                    }
                                } while (choicesetup != 0);
                                break;
                            case 6:
                                searchBook();
                                break;
                            case 0:
                                break;
                            default:
                                printf("Invalid input!!!\n");
                        }
                    } while (choice != 0);
                    break;
                case 2:
                    do {
                        menuMember();
                        scanf("%d", &choice);
                        getchar();
                        switch (choice) {
                            case 1:
                                Add_member();
                                break;
                            case 2:
                                show_member();
                                break;
                            case 3:
                                Update_member();
                                break;
                            case 4:
                                searchName();
                                break;
                            case 5:
                                status_Member();
                                break;
                            case 6:
                                Borrow_book();
                                break;
                            case 7:
                                re_book();
                                break;
                            case 0:
                                break;
                            default:
                                printf("Invalid input!!!\n");
                        }
                    } while (choice != 0);
                    break;
                case 0:
                    printf("Exiting the program.\n");
                    return 0;
                default:
                    printf("Invalid input!!!\n");
            }
        } while (choice0 != 0);
    }
    return 0;
}