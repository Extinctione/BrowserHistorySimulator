================================================================
  PROJECT TITLE  : Browser History Simulator
  LANGUAGE       : C Programming
  DATA STRUCTURE : Stack (Array-Based, Two-Stack Approach)
  COURSE         : BCA - Data Structures
  SUBMITTED TO   : [Dr. Deepak Mehta]
  SUBMITTED BY   : [Gadha Sivakumar]
  DATE           : [14.05.2026]
================================================================


----------------------------------------------------------------
1. PROJECT DESCRIPTION
----------------------------------------------------------------
This project simulates how a web browser manages its navigation
history (Back and Forward buttons) using the Stack data structure.

When you browse the internet:
  - Every page you visit gets pushed onto the Back Stack.
  - When you press BACK, the current page is pushed to the
    Forward Stack and the previous page is popped from Back Stack.
  - When you press FORWARD, the opposite happens.
  - When you visit a NEW page, the Forward Stack is cleared
    (exactly like real browsers such as Chrome and Firefox).

This program is menu-driven with 6 operations:
  1. Visit New Page
  2. Go Back
  3. Go Forward
  4. Show Current Page
  5. Display Browser History
  6. Exit


----------------------------------------------------------------
2. DATA STRUCTURE USED
----------------------------------------------------------------
  NAME    : Stack
  TYPE    : Array-Based (Static Memory)
  COUNT   : Two stacks used simultaneously

  Stack Structure (defined using 'struct' in C):
  +---------------------------+
  | pages[MAX][URL_SIZE]      |  <-- Array of URL strings
  | top                       |  <-- Integer pointer (-1 = empty)
  +---------------------------+

  The two stacks are:
  +----------------+       +------------------+
  |   BACK STACK   |       |  FORWARD STACK   |
  | (visited pages)|       | (pages ahead)    |
  +----------------+       +------------------+


----------------------------------------------------------------
3. WHY STACK IS USED? (Justification)
----------------------------------------------------------------
A Stack follows the LIFO principle:
    LIFO = Last In, First Out

This means the LAST page you visited is the FIRST one you
return to when you press the Back button. This is EXACTLY how
browser history works!

Example:
  You visit: Google -> YouTube -> Gmail
  Back Stack looks like:
    TOP --> Google
            (bottom)

  The LAST visited page before Gmail (i.e., YouTube) is the
  first to come back when you press Back.

No other data structure (like Queue or Array) naturally gives
us this behaviour. Stack is the perfect fit.


----------------------------------------------------------------
4. WHY TWO STACKS ARE REQUIRED?
----------------------------------------------------------------
One stack alone cannot support BOTH Back and Forward navigation.

  BACK STACK  --> Remembers where you came FROM
  FORWARD STACK --> Remembers where you can go FORWARD TO

When you press Back:
  - Current page is PUSHED to Forward Stack.
  - Previous page is POPPED from Back Stack.

When you press Forward:
  - Current page is PUSHED to Back Stack.
  - Next page is POPPED from Forward Stack.

When you visit a NEW page:
  - Current page is PUSHED to Back Stack.
  - Forward Stack is CLEARED (new path = no forward history).

This two-stack mechanism perfectly mirrors the behavior of
real-world browser navigation.


----------------------------------------------------------------
5. FUNCTIONS USED AND THEIR PURPOSE
----------------------------------------------------------------
  FUNCTION         DESCRIPTION
  -----------      -------------------------------------------
  initStack()      Initializes stack (sets top = -1)
  isEmpty()        Returns 1 if stack is empty, else 0
  isFull()         Returns 1 if stack is full, else 0
  push()           Adds a URL to the top of the stack
  pop()            Removes and returns the top URL
  peek()           Views the top URL without removing it
  displayStack()   Prints all URLs from top to bottom
  showMenu()       Prints the main menu
  main()           Drives the entire program with switch-case


----------------------------------------------------------------
6. HEADER FILES USED
----------------------------------------------------------------
  #include <stdio.h>    -- For printf(), scanf(), fgets()
  #include <string.h>   -- For strcpy(), strlen(), strcspn()
  #include <stdlib.h>   -- For general utilities (included for
                           portability / future extension)


----------------------------------------------------------------
7. TIME COMPLEXITY ANALYSIS
----------------------------------------------------------------

  OPERATION    | TIME COMPLEXITY | EXPLANATION
  -------------|-----------------|----------------------------
  push()       | O(1)            | Direct index access [top++]
  pop()        | O(1)            | Direct index access [top--]
  peek()       | O(1)            | Read pages[top], no removal
  isEmpty()    | O(1)            | Single comparison (top==-1)
  isFull()     | O(1)            | Single comparison
  displayStack()| O(n)           | Must print all n elements

  Space Complexity: O(n) where n = MAX (size of stack array)

  NOTE: O(1) means CONSTANT TIME - does NOT depend on how many
  pages are stored. This makes Stack extremely efficient for
  push and pop operations.


----------------------------------------------------------------
8. SAMPLE OUTPUT
----------------------------------------------------------------

  Welcome to Browser History Simulator!
  Built using Stack Data Structure in C.

  ============================================
       BROWSER HISTORY SIMULATOR
  ============================================
  1. Visit New Page
  2. Go Back
  3. Go Forward
  4. Show Current Page
  5. Display Browser History
  6. Exit
  ============================================
  Enter your choice: 1

  Enter URL to visit: www.google.com
  [OK] Now visiting: www.google.com

  Enter your choice: 1
  Enter URL to visit: www.youtube.com
  [OK] Now visiting: www.youtube.com

  Enter your choice: 1
  Enter URL to visit: www.gmail.com
  [OK] Now visiting: www.gmail.com

  Enter your choice: 5

  ============================================
       BROWSER HISTORY
  ============================================

  >> FORWARD HISTORY (pages ahead):
      (empty)

  >> CURRENT PAGE:
      [***] www.gmail.com  <-- YOU ARE HERE

  >> BACK HISTORY (pages behind):
      [TOP] --> www.youtube.com
                www.google.com

  Enter your choice: 2
  [BACK] Now on: www.youtube.com

  Enter your choice: 2
  [BACK] Now on: www.google.com

  Enter your choice: 3
  [FORWARD] Now on: www.youtube.com

  Enter your choice: 6
  Thank you for using Browser History Simulator!
  Goodbye!


----------------------------------------------------------------
9. HOW TO COMPILE AND RUN (GCC)
----------------------------------------------------------------
  Step 1: Open Command Prompt / Terminal
  Step 2: Navigate to project folder:
            cd "C:\ALLPROGRAMS\ds proj\BrowserHistorySimulator"
  Step 3: Compile:
            gcc main.c -o browser
  Step 4: Run:
            browser.exe         (Windows)
            ./browser           (Linux/Mac)


----------------------------------------------------------------
10. VIVA QUESTIONS AND ANSWERS
----------------------------------------------------------------

Q1. What is a Stack?
A.  A Stack is a linear data structure that works on the LIFO
    (Last In, First Out) principle. The element inserted last
    is the first one to be removed.

Q2. What are the two primary operations of a Stack?
A.  push() - inserts an element onto the top of the stack.
    pop()  - removes and returns the topmost element.

Q3. What is LIFO?
A.  LIFO stands for Last In, First Out. The most recently
    added element is the first to be removed. Think of a
    pile of plates - you pick from the top.

Q4. Why is Stack used for browser history?
A.  Because the most recently visited page should be the first
    one you go back to - which is exactly LIFO behavior.

Q5. Why do we need TWO stacks in this project?
A.  One stack (Back Stack) tracks visited pages. The other
    (Forward Stack) tracks pages for forward navigation. A
    single stack cannot support both directions independently.

Q6. What happens to the Forward Stack when a new page is visited?
A.  The Forward Stack is cleared (reset). This is identical to
    real browser behavior - visiting a new page removes the
    "forward" history.

Q7. What is the time complexity of push and pop?
A.  Both are O(1) - constant time, regardless of stack size.

Q8. What is the role of the 'top' variable?
A.  'top' is an integer that tracks the index of the topmost
    element. It starts at -1 (empty stack) and increments
    on push and decrements on pop.

Q9. What is stack overflow?
A.  When push() is called on a full stack (top == MAX - 1),
    it is called stack overflow. Our program checks isFull()
    before pushing to prevent this.

Q10. What is stack underflow?
A.   When pop() is called on an empty stack (top == -1),
     it is called stack underflow. Our program checks
     isEmpty() before popping to prevent this.

Q11. Can we use a Queue instead of a Stack here?
A.   No. A Queue follows FIFO (First In, First Out). For
     browser history, we need LIFO (most recently visited
     page comes back first), so Queue is not suitable.

Q12. What is the difference between peek() and pop()?
A.   peek() reads the top element WITHOUT removing it.
     pop() removes the top element and returns it.

Q13. What is the space complexity of this implementation?
A.   O(n) where n is the maximum size (MAX = 100).
     Memory is allocated statically for the full array
     regardless of actual elements stored.

Q14. What does initStack() do?
A.   It sets 'top' to -1, which marks the stack as empty
     and ready for use.

Q15. Why is the Forward Stack cleared on new page visit?
A.   Because the user has started a new browsing path. The
     previously available "forward" pages are no longer
     part of the current navigation chain.


----------------------------------------------------------------
11. DATA STRUCTURE JUSTIFICATION SUMMARY
----------------------------------------------------------------

  DATA STRUCTURE CHOSEN : Stack (Array-Based, Two Stacks)

  REASONS:
  (a) LIFO matches browser history perfectly.
  (b) push() and pop() are O(1) - very efficient.
  (c) Simple array-based implementation - easy to understand.
  (d) Two stacks neatly separate back and forward histories.
  (e) No dynamic memory needed - static arrays are beginner
      friendly and avoid pointer/malloc complexity.
  (f) Widely used in real-world browsers (Chrome, Firefox
      all use stack internally for navigation).

  ALTERNATIVES CONSIDERED AND REJECTED:
  - Linked List : More complex, uses pointers, harder to learn.
  - Queue       : FIFO does not match back-navigation behavior.
  - Array only  : Needs extra logic; Stack abstracts it cleanly.


----------------------------------------------------------------
12. FILES IN THIS PROJECT
----------------------------------------------------------------
  main.c      -- Complete C source code with comments
  README.txt  -- This file (project description, viva, analysis)


================================================================
  END OF PROJECT DOCUMENTATION
================================================================
