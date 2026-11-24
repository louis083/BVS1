#include "process.h"
#include "context.h"
#include <stddef.h>
#include <stdint.h>

static struct process *current_process = NULL;
static struct context os_context;

//first entry funktion
static void process_first_entry(void){
	current_process->entry();
	process_exit(0);
}

void process_create(struct process *process, process_entry_t entry){

	//entry funktion ist bekannt
	process->entry = entry;

	//process ist ready
	process->state = READY;
	process->exit_status = 0;

	//leert s[] beim aufruf vom process_create
	for(int i = 0; i<12; i++){
		process->context.s[i] = 0;
	}

	//definiert die obereste stelle des stackpointers
	//hier bekommt der stack pointer seinen eigenen stack storage und
	//wird korrekt alligned
	uintptr_t stack_top = (uintptr_t)(process->stack + STACK_SIZE);

	//korrektes ausrichten des stackpointers auf 16 byte
	//laut RISC-V ABI
	stack_top &= ~(uintptr_t)0xF;

	//hier bekommt der CPU seinen initialen context
	//setzt den stackpointer auf die oberste stelle (oben definiert)
	process->context.sp = stack_top;

	//speichert die addresse von der funktion process_first_entry in ra
	process->context.ra = (uintptr_t)process_first_entry;
}

void process_run(struct process *process){
	//fertiger prozess wird abgelehnt
	if(process->state == FINISHED){
		return;
	}

	//recorded welcher der ejtzige context ist (process (wow))
	//setzt den übergebenen process als den jetztigen process
	current_process = process;

	//setzt den process state auf running
	process->state = RUNNING;

	//OS wird gesichert (&os_context) und der prozess wird geladen
	//startet den context switch
	context_switch(&os_context, &process->context);
}

void process_yield(void){
	//markiert current process als ready
	current_process->state = READY;

	//restoriert den altern os context und speichert den prozess context
	context_switch(&current_process->context, &os_context);
}

void process_exit(int status){
	//status wird gemerkt
	current_process->exit_status = status;

	//als finished markieren
	current_process->state = FINISHED;

	//OS CPU context wird wiederhergestellt
	context_switch(&current_process->context, &os_context);
}

