#include <stdio.h>
#include <unistd.h>

int main(void){
    for(int i = 0; i < 10; i++){
    	FILE *f = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
	if(f == NULL){
	   perror("Khong mo duoc file");
	   return 1;
	}
	int t = 0;
	if(fscanf(f, "%d", &t) == 1) printf("Nhiet do: %.1f do C\n", t / 1000.0);
	fclose(f);
	sleep(1);
    }
    return 0;
}
