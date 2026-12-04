/*
 * CAMEO
 *
 * Copyright 2015 Institut Laue-Langevin
 *
 * Licensed under BSD 3-Clause and GPL-v3 as described in license files.
 * You may not use this work except in compliance with the Licences.
 *
 */

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cameo/api/cameo.h>

using namespace std;
using namespace cameo;

int main(int argc, char *argv[]) {

	int numberOfTimes = 1;

	if (argc > 2) {
		numberOfTimes = stoi(argv[1]);
	}

	This::init(argc, argv);

	bool useProxy = false;
	string endpoint = "tcp://localhost:11000";
	if (argc > 3) {
		useProxy = (string(argv[2]) == "true");
	}
	if (useProxy) {
		endpoint = "tcp://localhost:11000:12000";
	}

	unique_ptr<Server> server = Server::create(endpoint);
	server->init();

	// loop the number of times.
	for (int i = 0; i < numberOfTimes; ++i) {

		// start the application.
		server->start("veryfastcpp", option::OUTPUTSTREAM);
	}

	AppArray apps = server->connectAll("veryfastcpp");
	cout << apps.size() << " remaining apps" << endl;

	for (int i = 0; i < apps.size(); i++) {
		apps[i]->waitFor();
	}

	This::terminate();

	return 0;
}
