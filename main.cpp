#include "RequestHandler/RequestHandler.hpp"
#include "config/ConfigParser.hpp"
#include "config/ServerConfig2.hpp"
#include "Requests/server.hpp"
#include <iostream>
#include <vector>


void signalHandler(int signum) {
	if (signum == SIGINT) {
		// std::cout << "\n[INFO] SIGINT received, shutting down..." << std::endl;
		g_running = 0;  // tell eventLoop to exit
	}
}

int main(int argc, char* argv[])
{
	std::signal(SIGINT, signalHandler);

	ConfigParser parser;
	std::string configFile = (argc > 1) ? argv[1] : "default.conf";

	if (!parser.parseFile(configFile)) {
		std::cerr << "Error: Failed to parse configuration file" << std::endl;
		return 1;
	}

	if (!parser.isValid()) {
	std::cerr << "Error: Invalid configuration" << std::endl;
	return 1;
	}

	// Debug: Print loaded configuration
	parser.printConfig();

	// Get servers from configuration
	std::vector<ServerConfig*> servers = parser.getServers();
	if (servers.empty()) {
		std::cerr << "No servers defined in configuration." << std::endl;
		return 1;
	}

	// Create one Server instance to manage all sockets
	Server server;
	 std::cout << "[INFO] Starting server..." << std::endl;
	server.start(servers, configFile);
	std::cout << "[INFO] Server stopped" << std::endl;

	return 0;
}
