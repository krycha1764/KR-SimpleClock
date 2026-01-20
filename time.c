
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <termios.h>

int main(int argc, char *argv[]) {

	if(argc != 2) {
		printf("USAGE: %s <SERIAL_PORT>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int serial_port = open(argv[1], O_RDWR);
	if(serial_port < 0) {
		printf("CAN'T OPEN SERIAL PORT %d : %s\n", errno, strerror(errno));
		exit(EXIT_FAILURE);
	}

	struct termios tty;

	int ret = tcgetattr(serial_port, &tty);
	if(ret != 0) {
		printf("tcgetattr() ERROR %d : %s\n", errno, strerror(errno));
		exit(EXIT_FAILURE);
	}

	tty.c_cflag &= ~PARENB;
	tty.c_cflag &= ~CSTOPB;
	tty.c_cflag &= ~CSIZE;
	tty.c_cflag |= CS8;
	tty.c_cflag &= ~CRTSCTS;
	tty.c_cflag |= CREAD | CLOCAL;

	tty.c_lflag &= ~ICANON;
	tty.c_lflag &= ~ECHO;
	tty.c_lflag &= ~ECHOE;
	tty.c_lflag &= ~ECHONL;
	tty.c_lflag &= ~ISIG;

	tty.c_iflag &= ~(IXON | IXOFF | IXANY);
	tty.c_iflag &= ~(IGNBRK|BRKINT|PARMRK|ISTRIP|INLCR|IGNCR|ICRNL);

	tty.c_oflag &= ~OPOST;
	tty.c_oflag &= ~ONLCR;

	tty.c_cc[VTIME] = 10;
	tty.c_cc[VMIN] = 0;

	cfsetispeed(&tty, B115200);
	cfsetospeed(&tty, B115200);

	ret = tcsetattr(serial_port, TCSANOW, &tty);
	if(ret != 0) {
		printf("tcsetattr() ERROR %d : %s\n", errno, strerror(errno));
		exit(EXIT_FAILURE);
	}

	time_t c_time;
	struct tm c_time_tm;
	char text[256] = {0};

	c_time = time(NULL);
	localtime_r(&c_time, &c_time_tm);
	size_t size = sprintf(text, "S %02d:%02d:%02d %02d-%02d-%04d\n\r",
		c_time_tm.tm_hour, c_time_tm.tm_min, c_time_tm.tm_sec,
		c_time_tm.tm_mday, c_time_tm.tm_mon + 1, c_time_tm.tm_year + 1900);

	write(serial_port, text, size);

	printf("%s", text + 2);
	close(serial_port);
	exit(EXIT_SUCCESS);
}
