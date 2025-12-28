
#include "chatserver.h"
#include <signal.h>
#include "chatservice.h"

void resetHandler(int) {
	ChatService::getChatService()->reset();
	exit(0);
}

int main(int argc,char** argv) {

	if (argc < 3) {
		std::cerr << "format is wrong! ./server ip port" << endl;
	}

	signal(SIGINT, resetHandler);
	EventLoop loop;
	InetAddress addr(argv[1],(unsigned short)atoi(argv[2]));
	ChatServer server(&loop, addr, "chatserver");
	server.start();
	loop.loop();

	return 0;
}