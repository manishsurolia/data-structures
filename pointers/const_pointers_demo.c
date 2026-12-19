#include <stdio.h>

/* 1. char *const *cmd_argv
 *    - cmd_argv (outer pointer): Modifiable
 *    - *cmd_argv (inner pointer): CONSTANT (cannot replace strings in the array)
 *    - **cmd_argv (characters):   Modifiable (can edit characters inside a string)
 */
void demo_const_inner_ptr(char *const *cmd_argv) {
    printf("--- 1. char *const *cmd_argv ---\n");

    // VALID: Modifying character data (**cmd_argv)
    // Safe here because main() passed modifiable char arrays, not string literals.
    cmd_argv[0][0] = 'X';
    printf("Modified character: %s\n", cmd_argv[0]);

    // VALID: Moving the outer pointer (cmd_argv)
    cmd_argv++;
    printf("Advanced outer pointer to next string: %s\n", *cmd_argv);

    // INVALID: Modifying the inner pointer (*cmd_argv)
    // Error: assignment of read-only location '*cmd_argv'
    // cmd_argv[0] = "new_arg";
}

/* 2. char **const ptr
 *    - ptr (outer pointer):  CONSTANT (cannot move or reassign ptr)
 *    - *ptr (inner pointer): Modifiable
 *    - **ptr (characters):   Modifiable
 */
void demo_const_outer_ptr(char **const ptr) {
    printf("\n--- 2. char **const ptr ---\n");

    // VALID: Modifying character data (**ptr)
    ptr[0][0] = 'Y';

    // VALID: Reassigning an inner pointer (*ptr)
    ptr[1] = "replaced_string";
    printf("Replaced inner pointer: %s, %s\n", ptr[0], ptr[1]);

    // INVALID: Moving or reassigning the outer pointer (ptr)
    // Error: assignment of read-only parameter 'ptr'
    // ptr++;
}

/* 3. const char *const *argv (Standard for functions like execve)
 *    - argv (outer pointer):  Modifiable (can iterate through the list)
 *    - *argv (inner pointer): CONSTANT (cannot swap pointers in the array)
 *    - **argv (characters):   CONSTANT (cannot edit string contents)
 */
void demo_fully_readonly_elements(const char *const *argv) {
    printf("\n--- 3. const char *const *argv ---\n");

    // VALID: Moving the outer pointer to iterate
    while (*argv != NULL) {
        printf("Reading: %s\n", *argv);
        argv++;
    }

    // INVALID: Modifying character data (**argv)
    // Error: assignment of read-only location '*(*argv)'
    // argv[0][0] = 'Z';

    // INVALID: Modifying inner pointer (*argv)
    // Error: assignment of read-only location '*argv'
    // argv[0] = "hack";
}

int main(void) {
    // Use modifiable char arrays (stack memory) so editing characters won't segfault
    char arg0[] = "ls";
    char arg1[] = "-la";
    char *args[] = { arg0, arg1, NULL };

    // 1. Pass to char *const *
    demo_const_inner_ptr(args);

    // 2. Pass to char **const
    demo_const_outer_ptr(args);

    // 3. Pass to const char *const *
    // Note: Explicit cast is required in C when converting 'char **' to 'const char *const *'
    // to prevent subtle type-safety holes.
    demo_fully_readonly_elements((const char *const *)args);

    return 0;
}
