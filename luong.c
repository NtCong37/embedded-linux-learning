#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/input.h>
#include <pthread.h>
#include <stdatomic.h>

#define LED "/sys/class/leds/user/"

atomic_int cho_ms = 500;		//biến chung, đặt ngoài main

int ghi(const char* file, const char * giatri){
	FILE *f = fopen(file, "w");
	if(f == NULL){
		perror(file);
		return -1;
	}
	fprintf(f, "%s", giatri);
	fclose(f);
	return 0;
}

void *nhay_den(void *arg){
	(void)arg;
	while(1){
		ghi(LED "brightness", "1");
		usleep(cho_ms * 1000);
		ghi(LED "brightness", "0");
		usleep(cho_ms * 1000);
	}
	return NULL;
}

int main(void){
	int fd = open("/dev/input/event5", O_RDONLY);
	if (fd < 0){
		perror("open");
		return 1;
	}
	ghi(LED "trigger", "none");

	struct input_event e;

	pthread_t luong;
	if(pthread_create(&luong, NULL, nhay_den, NULL) != 0){
		printf("khong tao duoc luong\n");
		return 1;
	}

	while(read(fd, &e, sizeof(e)) == sizeof(e)){
		if(e.type == EV_KEY && e.value == 1){
			if(e.code == KEY_VOLUMEUP && cho_ms > 100){
				cho_ms -= 100;
			}
			else if(e.code == KEY_VOLUMEDOWN && cho_ms < 1000){
				cho_ms += 100;
			}
			printf("Cho: %d ms\n", cho_ms);
		}
	}
	close(fd);
	return 0;
}
