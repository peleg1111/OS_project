#include "stdio.h"
#include "idt.h"
#include "key_board.h"
#include "timer.h"
#include "memory.h"
#include "VM_area.h"
#include "thread.h"


#include "process_test.h"
#include "memory_test.h"

void set_up_kernel();
void x();

void main()
{

    set_up_kernel();    
    Thread* t = create_processe(x);
    start_thread(t);

    while(1){
        __asm__ __volatile__("hlt");
    }
}

void x(){
    int* x1 = malloc(kb1 * 9 * sizeof(int));
    if(!x1){
        return;
    }
    for(int i = 0; i< kb1 * 9; i++){
        x1[i] = 0;
    }

    while (1)
    {
        /* code */
    }
    
}
//  מאפס את ההגדרות של הקרנל ומכין אותו לשימוש  
void set_up_kernel() {
    terminal_init();
    clear_screen();

    pic_remap();
    load_idt();

    memory_init();

    init_timer(250);
    init_threading();

    header_msg();

    __asm__ __volatile__("sti"); // פתיחת פסיקות
}



