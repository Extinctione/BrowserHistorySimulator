/*
 ============================================================
  PROJECT     : Browser History Simulator
  TOPIC       : Stack Data Structure
  LANGUAGE    : C
  SUBMITTED BY: [Gadha Sivakumar]
  COURSE      : BCA - Data Structures
 ============================================================

  DESCRIPTION:
  This program simulates how a web browser manages its history
  using two stacks:
    1. Back Stack  - stores pages you have visited
    2. Forward Stack - stores pages you went back from

  Just like clicking Back/Forward buttons in a real browser!
 ============================================================
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* -------------------------------------------------------
   CONSTANTS
   ------------------------------------------------------- */
#define MAX 100          /* Maximum number of pages in history */
#define URL_SIZE 200     /* Maximum length of a URL string     */

/* -------------------------------------------------------
   STRUCTURE DEFINITION
   A Stack holds an array of URL strings and a top pointer.
   ------------------------------------------------------- */
struct Stack {
    char pages[MAX][URL_SIZE];  /* Array to store URLs      */
    int  top;                   /* Index of topmost element */
};

/* -------------------------------------------------------
   FUNCTION: initStack
   PURPOSE : Initialize a stack (set top to -1 = empty)
   ------------------------------------------------------- */
void initStack(struct Stack *s) {
    s->top = -1;
}

/* -------------------------------------------------------
   FUNCTION: isEmpty
   PURPOSE : Check whether a stack has no elements
   RETURNS : 1 (true) if empty, 0 (false) otherwise
   ------------------------------------------------------- */
int isEmpty(struct Stack *s) {
    return (s->top == -1);
}

/* -------------------------------------------------------
   FUNCTION: isFull
   PURPOSE : Check whether a stack has reached capacity
   RETURNS : 1 (true) if full, 0 (false) otherwise
   ------------------------------------------------------- */
int isFull(struct Stack *s) {
    return (s->top == MAX - 1);
}

/* -------------------------------------------------------
   FUNCTION: push
   PURPOSE : Add (push) a URL onto the top of the stack
   TIME COMPLEXITY: O(1)
   ------------------------------------------------------- */
void push(struct Stack *s, char *url) {
    if (isFull(s)) {
        printf("\n  [!] History is full! Cannot add more pages.\n");
        return;
    }
    s->top++;                           /* Move top up by one   */
    strcpy(s->pages[s->top], url);      /* Copy URL into stack  */
}

/* -------------------------------------------------------
   FUNCTION: pop
   PURPOSE : Remove (pop) the top URL from the stack
             and store it in 'url' buffer provided by caller
   TIME COMPLEXITY: O(1)
   ------------------------------------------------------- */
void pop(struct Stack *s, char *url) {
    if (isEmpty(s)) {
        url[0] = '\0';   /* Return empty string if stack is empty */
        return;
    }
    strcpy(url, s->pages[s->top]);  /* Copy top URL to caller buffer */
    s->top--;                        /* Move top down by one          */
}

/* -------------------------------------------------------
   FUNCTION: peek
   PURPOSE : Look at the top URL without removing it
   ------------------------------------------------------- */
void peek(struct Stack *s, char *url) {
    if (isEmpty(s)) {
        url[0] = '\0';
        return;
    }
    strcpy(url, s->pages[s->top]);
}

/* -------------------------------------------------------
   FUNCTION: displayStack
   PURPOSE : Print all URLs stored in a stack (top to bottom)
   ------------------------------------------------------- */
void displayStack(struct Stack *s, char *label) {
    if (isEmpty(s)) {
        printf("      (empty)\n");
        return;
    }
    for (int i = s->top; i >= 0; i--) {
        if (i == s->top)
            printf("      [TOP] --> %s\n", s->pages[i]);
        else
            printf("             %s\n", s->pages[i]);
    }
}

/* -------------------------------------------------------
   FUNCTION: printDivider
   PURPOSE : Print a visual separator line
   ------------------------------------------------------- */
void printDivider() {
    printf("\n  ============================================\n");
}

/* -------------------------------------------------------
   FUNCTION: showMenu
   PURPOSE : Display the main menu options
   ------------------------------------------------------- */
void showMenu() {
    printDivider();
    printf("       BROWSER HISTORY SIMULATOR\n");
    printDivider();
    printf("  1. Visit New Page\n");
    printf("  2. Go Back\n");
    printf("  3. Go Forward\n");
    printf("  4. Show Current Page\n");
    printf("  5. Display Browser History\n");
    printf("  6. Exit\n");
    printDivider();
    printf("  Enter your choice: ");
}

/* ============================================================
   MAIN FUNCTION
   ============================================================ */
int main() {
    /* Declare two stacks: one for back history, one for forward */
    struct Stack backStack;     /* Stores visited pages          */
    struct Stack forwardStack;  /* Stores pages for forward nav  */

    /* Initialize both stacks */
    initStack(&backStack);
    initStack(&forwardStack);

    /* currentPage holds the URL the user is currently on */
    char currentPage[URL_SIZE];
    char tempURL[URL_SIZE];
    int  choice;

    currentPage[0] = '\0';  /* No page open at start */

    printf("\n  Welcome to Browser History Simulator!\n");
    printf("  Built using Stack Data Structure in C.\n");

    /* ---- Main Program Loop ---- */
    do {
        showMenu();
        scanf("%d", &choice);
        getchar();  /* consume leftover newline from scanf */

        switch (choice) {

            /* ------------------------------------------------
               CASE 1: Visit a New Page
               - Push current page onto Back Stack
               - Set new URL as Current Page
               - Clear the Forward Stack (just like a real browser!)
               ------------------------------------------------ */
            case 1: {
                char newURL[URL_SIZE];
                printf("\n  Enter URL to visit: ");
                fgets(newURL, URL_SIZE, stdin);
                newURL[strcspn(newURL, "\n")] = '\0';  /* Remove newline */

                if (strlen(newURL) == 0) {
                    printf("\n  [!] URL cannot be empty.\n");
                    break;
                }

                /* Save current page into Back Stack before navigating */
                if (strlen(currentPage) > 0) {
                    push(&backStack, currentPage);
                }

                /* Update current page */
                strcpy(currentPage, newURL);

                /* Clear Forward Stack (new navigation clears forward history) */
                initStack(&forwardStack);

                printf("\n  [OK] Now visiting: %s\n", currentPage);
                break;
            }

            /* ------------------------------------------------
               CASE 2: Go Back
               - Pop from Back Stack -> becomes new Current Page
               - Push old Current Page onto Forward Stack
               ------------------------------------------------ */
            case 2: {
                if (isEmpty(&backStack)) {
                    printf("\n  [!] No previous page to go back to.\n");
                    break;
                }

                /* Push current page onto Forward Stack */
                if (strlen(currentPage) > 0) {
                    push(&forwardStack, currentPage);
                }

                /* Pop the previous page from Back Stack */
                pop(&backStack, tempURL);
                strcpy(currentPage, tempURL);

                printf("\n  [BACK] Now on: %s\n", currentPage);
                break;
            }

            /* ------------------------------------------------
               CASE 3: Go Forward
               - Pop from Forward Stack -> becomes new Current Page
               - Push old Current Page onto Back Stack
               ------------------------------------------------ */
            case 3: {
                if (isEmpty(&forwardStack)) {
                    printf("\n  [!] No forward page available.\n");
                    break;
                }

                /* Push current page onto Back Stack */
                if (strlen(currentPage) > 0) {
                    push(&backStack, currentPage);
                }

                /* Pop the next page from Forward Stack */
                pop(&forwardStack, tempURL);
                strcpy(currentPage, tempURL);

                printf("\n  [FORWARD] Now on: %s\n", currentPage);
                break;
            }

            /* ------------------------------------------------
               CASE 4: Show Current Page
               ------------------------------------------------ */
            case 4: {
                if (strlen(currentPage) == 0) {
                    printf("\n  [!] No page is currently open.\n");
                } else {
                    printf("\n  [CURRENT PAGE] --> %s\n", currentPage);
                }
                break;
            }

            /* ------------------------------------------------
               CASE 5: Display Full Browser History
               ------------------------------------------------ */
            case 5: {
                printDivider();
                printf("       BROWSER HISTORY\n");
                printDivider();

                printf("\n  >> FORWARD HISTORY (pages ahead):\n");
                displayStack(&forwardStack, "Forward");

                printf("\n  >> CURRENT PAGE:\n");
                if (strlen(currentPage) == 0)
                    printf("      (no page open)\n");
                else
                    printf("      [***] %s  <-- YOU ARE HERE\n", currentPage);

                printf("\n  >> BACK HISTORY (pages behind):\n");
                displayStack(&backStack, "Back");

                printDivider();
                break;
            }

            /* ------------------------------------------------
               CASE 6: Exit
               ------------------------------------------------ */
            case 6: {
                printf("\n  Thank you for using Browser History Simulator!\n");
                printf("  Goodbye!\n\n");
                break;
            }

            /* ------------------------------------------------
               DEFAULT: Invalid Input
               ------------------------------------------------ */
            default: {
                printf("\n  [!] Invalid choice. Please enter 1-6.\n");
            }

        } /* end switch */

    } while (choice != 6);  /* Loop until user chooses Exit */

    return 0;
}

/*
 ============================================================
  END OF PROGRAM
 ============================================================
*/
