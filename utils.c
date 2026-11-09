#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "structures.h"
#include "utils.h"


int selectProcces() {

}


int addProcces(Machine machine, PCB pcb) {
    for(int i = 0; i < machine.num_cpus; i++) {
        for(int j = 0; i < machine.num_cores) {
            for (int z = 0; z < machine.num_hwthreads; z++) {
                if(machine.cpus[i].cores[j].hwthreads[z].egorea == BUK) {
                    
                    return 0;
                }
            }
        }
    }

}