/*
 * CAMEO
 *
 * Copyright 2015 Institut Laue-Langevin
 *
 * Licensed under BSD 3-Clause and GPL-v3 as described in license files.
 * You may not use this work except in compliance with the Licences.
 *
 */

#include <nanobind/nanobind.h>
#include <nanobind/stl/unique_ptr.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/optional.h>
#include <nanobind/stl/vector.h>
#include <cameo/api/cameo.h>

namespace nb = nanobind;
using namespace nb::literals;

using namespace cameo;
using namespace cameo::coms;

#include <iostream>

NB_MODULE(cameopy, m) {

	m.doc() = "Python binding of Cameo C++ API"; // optional module docstring
	m.def("toString", &toString, "Function converting numerical state to its string representation");

	auto sm = m.def_submodule("state", "State module");

	sm.attr("NIL")                = state::NIL;
	sm.attr("STARTING")           = state::STARTING;
	sm.attr("RUNNING")            = state::RUNNING;
	sm.attr("STOPPING")           = state::STOPPING;
	sm.attr("KILLING")            = state::KILLING;
	sm.attr("PROCESSING_FAILURE") = state::PROCESSING_FAILURE;
	sm.attr("FAILURE")            = state::FAILURE;
	sm.attr("SUCCESS")            = state::SUCCESS;
	sm.attr("STOPPED")            = state::STOPPED;
	sm.attr("KILLED")             = state::KILLED;

	auto om = m.def_submodule("option", "Option module");

	om.attr("OUTPUTSTREAM")       = option::OUTPUTSTREAM;
	om.attr("UNLINKED")           = option::UNLINKED;
	om.attr("USE_PROXY")          = option::USE_PROXY;

	// Exceptions
	nb::exception<UnregisteredApplicationException>(m, "UnregisteredApplicationException");
	nb::exception<InvalidArgumentException>(m, "InvalidArgumentException");
	nb::exception<SocketException>(m, "SocketException");
	nb::exception<ConnectionTimeout>(m, "ConnectionTimeout");
	nb::exception<StartException>(m, "StartException");
	nb::exception<InitException>(m, "InitException");

	// Important note:
	// The call_guard policy is set to py::gil_scoped_release for all bindings except for getters and setters that use a local member of the object.
	// If the policy is not set, the bindings are blocking other Python running threads.

	nb::class_<Endpoint>(m, "Endpoint")
		.def(nb::init<const std::string&, const std::string&, int>())
		.def(nb::init<const std::string&, int>())
		.def("getProtocol", &Endpoint::getProtocol)
		.def("getAddress", &Endpoint::getAddress)
		.def("getPort", &Endpoint::getPort)
		.def_static("parse", &Endpoint::parse)
		.def("withPort", &Endpoint::withPort, "port"_a)
		//.def(nb::self == nb::self)
		//.def(nb::self != nb::self)
		.def("__str__", &Endpoint::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<ServerAndApp>(m, "ServerAndApp")
		.def("getServer", &ServerAndApp::getServer, nb::rv_policy::reference)
		.def("hasApp", &ServerAndApp::hasApp)
		.def("getApp", &ServerAndApp::getApp, nb::rv_policy::reference)
		.def("terminate", &ServerAndApp::terminate, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<This>(m, "This")
		.def_static("init", [](nb::list argv) {

									// Get the number of args.
									size_t n = argv.size();

									// Temporary arrays for storing the string args and the pointers to char.
									std::vector<std::string> argvs;
									std::vector<char*> cstrs;

									cstrs.reserve(n);
									argvs.reserve(n);

									for (size_t i = 0; i < n; ++i) {
										std::string arg = nb::cast<std::string>(argv[i]);
										argvs.push_back(arg);
									}

									for (size_t i = 0; i < n; ++i) {
										cstrs.push_back(const_cast<char*>(argvs[i].c_str()));
									}

									// Init with common char* args.
									This::init(n, cstrs.data());

								}, nb::arg("argv"), nb::call_guard<nb::gil_scoped_release>(), "initialize the application")
		.def_static("init", nb::overload_cast<const std::string&, const std::string&>(&This::init), "name"_a, "endpoint"_a, nb::call_guard<nb::gil_scoped_release>())
		.def_static("terminate", &This::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def_static("getName", &This::getName)
		.def_static("getId", &This::getId)
		.def_static("setTimeout", &This::setTimeout, "value"_a)
		.def_static("getTimeout", &This::getTimeout)
		.def_static("getEndpoint", &This::getEndpoint)
		.def_static("getServer", &This::getServer, nb::rv_policy::reference)
		.def_static("getCom", &This::getCom)
		.def_static("isAvailable", &This::isAvailable, "timeout"_a = 10000, nb::call_guard<nb::gil_scoped_release>()) //, nb::arg("timeout") = 1000) // this does not work!
		.def_static("isStopping", &This::isStopping)
		.def_static("handleStop", &This::handleStop, "function"_a, "stoppingTime"_a = -1, nb::call_guard<nb::gil_scoped_release>())
		.def_static("cancelAll", &This::cancelAll, nb::call_guard<nb::gil_scoped_release>())
		.def_static("setRunning", &This::setRunning, nb::call_guard<nb::gil_scoped_release>())
		.def_static("setResult", &This::setResult, "data"_a, nb::call_guard<nb::gil_scoped_release>())
		.def_static("connectToStarter", &This::connectToStarter, "options"_a = 0, "timeout"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def_static("heartbeat", &This::heartbeat, "period"_a, "timeout"_a = 10, nb::call_guard<nb::gil_scoped_release>())
		.def_static("noHeartbeat", &This::noHeartbeat, nb::call_guard<nb::gil_scoped_release>())
		.def_static("__str__", &This::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<Output>(m, "Output")
		.def("getId", &Output::getId)
		.def("getMessage", &Output::getMessage)
		.def("isEndOfLine", &Output::isEndOfLine)
		.def("__str__", &Output::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<OutputStreamSocket>(m, "OutputStreamSocket")
		.def("terminate", &OutputStreamSocket::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("receive", &OutputStreamSocket::receive, nb::call_guard<nb::gil_scoped_release>())
		.def("cancel", &OutputStreamSocket::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("hasEnded", &OutputStreamSocket::hasEnded, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &OutputStreamSocket::isCanceled);

	nb::class_<App>(m, "App")
		.def("terminate", &App::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("getName", &App::getName)
		.def("getId", &App::getId)
		.def("getEndpoint", &App::getEndpoint)
		.def("getNameId", &App::getNameId)
		//.def("getCom", &App::getCom)
		.def("hasResult", &App::hasResult)
		.def("connect", &App::connect, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("stop", &App::stop, nb::call_guard<nb::gil_scoped_release>())
		.def("kill", &App::kill, nb::call_guard<nb::gil_scoped_release>())
		.def("waitFor", nb::overload_cast<>(&App::waitFor), nb::call_guard<nb::gil_scoped_release>())
		.def("waitFor", nb::overload_cast<int>(&App::waitFor), "states"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("cancel", &App::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("getLastState", &App::getLastState, nb::call_guard<nb::gil_scoped_release>())
		.def("getState", &App::getState, nb::call_guard<nb::gil_scoped_release>())
		.def("getPastStates", &App::getPastStates, nb::call_guard<nb::gil_scoped_release>())
		.def("getExitCode", &App::getExitCode)
		.def("getResult", [](App* app) {

				// Release the GIL for the blocking call getResult().
				nb::gil_scoped_release release;

				auto result = app->getResult();

				// Acquire the GIL for security.
				nb::gil_scoped_acquire acquire;

				std::optional<nb::bytes> bytesResult;
				if (result.has_value()) {
					const std::string& result1 = result.value();
					bytesResult = nb::bytes(result1.c_str(), result1.size());
				}
				return bytesResult;
			 })
		.def("getStringResult", &App::getResult, nb::call_guard<nb::gil_scoped_release>())
		.def("getOutputStreamSocket", &App::getOutputStreamSocket)
		.def("__str__", &App::toString, nb::call_guard<nb::gil_scoped_release>());

	//nb::class_<AppArray>(m, "AppArray");

	nb::class_<Server>(m, "Server")
		.def_static("create", nb::overload_cast<const std::string&, int>(&Server::create), "endpoint"_a, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &Server::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &Server::isReady)
		.def("terminate", &Server::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &Server::isTerminated)
		.def("setTimeout", &Server::setTimeout, "value"_a)
		.def("getTimeout", &Server::getTimeout)
		.def("setPinged", &Server::setPinged)
		.def("isPinged", &Server::isPinged)
		.def("ping", &Server::ping)
		.def("getEndpoint", &Server::getEndpoint)
		.def("getVersion", &Server::getVersion)
		.def("isAvailable", nb::overload_cast<>(&Server::isAvailable, nb::const_), nb::call_guard<nb::gil_scoped_release>())
		.def("isAvailable", nb::overload_cast<int>(&Server::isAvailable, nb::const_), "timeout"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("start", nb::overload_cast<const std::string&, int>(&Server::start), "name"_a, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("start", nb::overload_cast<const std::string&, const std::vector<std::string>&, int>(&Server::start), "name"_a, "args"_a, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("connectAll", &Server::connectAll, "name"_a, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("connect", nb::overload_cast<const std::string&, int>(&Server::connect), "name"_a, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("connect", nb::overload_cast<int, int>(&Server::connect), "id"_a, "options"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("killAllAndWaitFor", &Server::killAllAndWaitFor, "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("getApplicationConfigs", &Server::getApplicationConfigs, nb::call_guard<nb::gil_scoped_release>())
		.def("getApplicationInfos", nb::overload_cast<>(&Server::getApplicationInfos, nb::const_), nb::call_guard<nb::gil_scoped_release>())
		.def("getApplicationInfos", nb::overload_cast<const std::string&>(&Server::getApplicationInfos, nb::const_), "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("getPorts", &Server::getPorts, nb::call_guard<nb::gil_scoped_release>())
		.def("getState", &Server::getState, "id"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("getPastStates", &Server::getPastStates, "id"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("__str__", &Server::toString, nb::call_guard<nb::gil_scoped_release>());


	///////////////////////////////////////////////////////////////////////////
	// app
	//
	// Submodules can be part of a different C++ library: https://hopstorawpointers.blogspot.com/2018/06/pybind11-and-python-sub-modules.html

	auto am = m.def_submodule("app", "App module");

	nb::class_<App::Config>(am, "Config")
		.def(nb::init<const std::string&, const std::string&, bool, bool, int, int>())
		.def("getName", &App::Config::getName)
		.def("getDescription", &App::Config::getDescription)
		.def("getMultiple", &App::Config::getMultiple)
		.def("canRestart", &App::Config::canRestart)
		.def("getStartingTime", &App::Config::getStartingTime)
		.def("getStoppingTime", &App::Config::getStoppingTime)
		.def("__str__", &App::Config::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<App::Info>(am, "Info")
		.def(nb::init<const std::string&, int, int, state::Value, state::Value, const std::string&>())
		.def("getId", &App::Info::getId)
		.def("getState", &App::Info::getState)
		.def("getPastStates", &App::Info::getPastStates)
		.def("getArgs", &App::Info::getArgs)
		.def("getName", &App::Info::getName)
		.def("getPid", &App::Info::getPid)
		.def("__str__", &App::Info::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<App::Port>(am, "Port")
		.def(nb::init<int, const std::string&, const std::string&>())
		.def("getPort", &App::Port::getPort)
		.def("getStatus", &App::Port::getStatus)
		.def("getOwner", &App::Port::getOwner)
		.def("__str__", &App::Port::toString, nb::call_guard<nb::gil_scoped_release>());



	///////////////////////////////////////////////////////////////////////////
	// coms
	auto cm = m.def_submodule("coms", "Communication patterns module");

	nb::class_<Publisher>(cm, "Publisher")
		.def_static("create", &Publisher::create, "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("setSyncSubscribers", &Publisher::setSyncSubscribers, nb::call_guard<nb::gil_scoped_release>())
		.def("setWaitForSubscribers", &Publisher::setWaitForSubscribers, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &Publisher::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &Publisher::isReady)
		.def("terminate", &Publisher::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &Publisher::isTerminated)
		.def("getName", &Publisher::getName)
		.def("cancel", &Publisher::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &Publisher::isCanceled)
		.def("send", [](Publisher& publisher, nb::handle data) {
									if (nb::isinstance<nb::str>(data)) {
										publisher.send(nb::cast<std::string>(data));
									}
									else if (nb::isinstance<nb::bytes>(data)) {

										nb::bytes b = nb::cast<nb::bytes>(data);
										publisher.send(std::string(b.c_str(), b.size()));
									}
									else {
										throw nb::type_error("Expected str or bytes");
									}
								}, "message"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("sendTwoParts", [](Publisher& publisher, nb::handle data1, nb::handle data2) {
									if (nb::isinstance<nb::str>(data1) and nb::isinstance<nb::str>(data2)) {
										publisher.sendTwoParts(nb::cast<std::string>(data1), nb::cast<std::string>(data2));
									}
									else if (nb::isinstance<nb::bytes>(data1) and nb::isinstance<nb::bytes>(data2)) {

										nb::bytes b1 = nb::cast<nb::bytes>(data1);
										nb::bytes b2 = nb::cast<nb::bytes>(data2);
										publisher.sendTwoParts(std::string(b1.c_str(), b1.size()), std::string(b2.c_str(), b2.size()));
									}
									else {
										throw nb::type_error("Expected str or bytes");
									}
								}, "messagePart1"_a, "messagePart2"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("sendEnd", &Publisher::sendEnd, nb::call_guard<nb::gil_scoped_release>())
		.def("publish", [](Publisher& publisher, nb::handle data) {
									if (nb::isinstance<nb::str>(data)) {
										publisher.publish(nb::cast<std::string>(data));
									}
									else if (nb::isinstance<nb::bytes>(data)) {

										nb::bytes b1 = nb::cast<nb::bytes>(data);
										publisher.publish(std::string(b1.c_str(), b1.size()));
									}
									else {
										throw nb::type_error("Expected str or bytes");
									}
								}, "message"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("publish", [](Publisher& publisher, nb::handle data1, nb::handle data2) {
									if (nb::isinstance<nb::str>(data1) and nb::isinstance<nb::str>(data2)) {
										publisher.publish(nb::cast<std::string>(data1), nb::cast<std::string>(data2));
									}
									else if (nb::isinstance<nb::bytes>(data1) and nb::isinstance<nb::bytes>(data2)) {

										nb::bytes b1 = nb::cast<nb::bytes>(data1);
										nb::bytes b2 = nb::cast<nb::bytes>(data2);
										publisher.publish(std::string(b1.c_str(), b1.size()), std::string(b2.c_str(), b2.size()));
									}
									else {
										throw nb::type_error("Expected str or bytes");
									}
								}, "messagePart1"_a, "messagePart2"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("publishEnd", &Publisher::publishEnd, nb::call_guard<nb::gil_scoped_release>())
		.def("hasEnded", &Publisher::hasEnded)
		.def("setPinged", &Server::setPinged)
		.def("isPinged", &Server::isPinged)
		.def("ping", &Publisher::ping)
		.def("__str__", &Publisher::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<Subscriber>(cm, "Subscriber")
		.def_static("create", &Subscriber::create, "app"_a, "publisherName"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("setCheckApp", &Subscriber::setCheckApp, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &Subscriber::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &Subscriber::isReady)
		.def("setTimeout", &Subscriber::setTimeout)
		.def("getTimeout", &Subscriber::getTimeout)
		.def("setPollingTime", &Subscriber::setPollingTime)
		.def("terminate", &Subscriber::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &Subscriber::isTerminated)
		.def("getPublisherName", &Subscriber::getPublisherName)
		.def("getAppName", &Subscriber::getAppName)
		.def("getAppId", &Subscriber::getAppId)
		.def("getAppEndpoint", &Subscriber::getAppEndpoint)
		.def("hasEnded", &Subscriber::hasEnded)
		.def("receive", [](Subscriber* subscriber) {

				// Release the GIL for the blocking call getResult().
				nb::gil_scoped_release release;

				auto result = subscriber->receive();

				// Acquire the GIL for security.
				nb::gil_scoped_acquire acquire;

				std::optional<nb::bytes> bytesResult;
				if (result.has_value()) {
					const std::string& result1 = result.value();
					bytesResult = nb::bytes(result1.c_str(), result1.size());
				}
				return bytesResult;
			})
		.def("receiveString", &Subscriber::receive, nb::call_guard<nb::gil_scoped_release>())
		.def("receiveTwoParts", [](Subscriber* subscriber) {

				// Release the GIL for the blocking call getResult().
				nb::gil_scoped_release release;

				auto result = subscriber->receiveTwoParts();

				// Acquire the GIL for security: creation of nb::tuple crashes on Ubuntu 22 otherwise.
				nb::gil_scoped_acquire acquire;

				std::optional<nb::tuple> tupleResult;
				if (result.has_value()) {
					const std::string& result1 = std::get<0>(result.value());
					const std::string& result2 = std::get<1>(result.value());
					tupleResult = nb::make_tuple(nb::bytes(result1.c_str(), result1.size()), nb::bytes(result2.c_str(), result2.size()));
				}
				return tupleResult;
			})
		.def("cancel", &Subscriber::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &Subscriber::isCanceled)
		.def("hasTimedout", &Subscriber::hasTimedout)
		.def("__str__", &Subscriber::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<Requester>(cm, "Requester")
		.def_static("create", &Requester::create, "app"_a, "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("setCheckApp", &Requester::setCheckApp, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &Requester::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &Requester::isReady)
		.def("terminate", &Requester::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &Requester::isTerminated)
		.def("setTimeout", &Requester::setTimeout)
		.def("getTimeout", &Requester::getTimeout)
		.def("setPollingTime", &Requester::setPollingTime)
		.def("getName", &Requester::getResponderName)
		.def("getAppName", &Requester::getAppName)
		.def("getAppId", &Requester::getAppId)
		.def("getAppEndpoint", &Requester::getAppEndpoint)
		.def("send", [](Requester& requester, nb::handle data) {
									if (nb::isinstance<nb::str>(data)) {
										requester.send(nb::cast<std::string>(data));
									}
									else if (nb::isinstance<nb::bytes>(data)) {

										nb::bytes b = nb::cast<nb::bytes>(data);
										requester.send(std::string(b.c_str(), b.size()));
									}
									else {
										throw nb::type_error("Expected str or bytes");
									}
								}, "message"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("sendTwoParts", [](Requester& requester, nb::handle data1, nb::handle data2) {
									if (nb::isinstance<nb::str>(data1) and nb::isinstance<nb::str>(data2)) {
										requester.sendTwoParts(nb::cast<std::string>(data1), nb::cast<std::string>(data2));
									}
									else if (nb::isinstance<nb::bytes>(data1) and nb::isinstance<nb::bytes>(data2)) {

										nb::bytes b1 = nb::cast<nb::bytes>(data1);
										nb::bytes b2 = nb::cast<nb::bytes>(data2);
										requester.sendTwoParts(std::string(b1.c_str(), b1.size()), std::string(b2.c_str(), b2.size()));
									}
									else {
										throw nb::type_error("Expected str or bytes");
									}
								}, "messagePart1"_a, "messagePart2"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("receive", [](Requester* requester) {

				// Release the GIL for the blocking call.
				nb::gil_scoped_release release;

				auto result = requester->receive();

				// Acquire the GIL for security.
				nb::gil_scoped_acquire acquire;

				std::optional<nb::bytes> bytesResult;
				if (result.has_value()) {
					const std::string& result1 = result.value();
					bytesResult = nb::bytes(result1.c_str(), result1.size());
				}
				return bytesResult;
			 })
		.def("receiveString", &Requester::receive, nb::call_guard<nb::gil_scoped_release>())
		.def("startRequest", &Requester::startRequest, nb::call_guard<nb::gil_scoped_release>())
		.def("endRequest", &Requester::endRequest, nb::call_guard<nb::gil_scoped_release>())
		.def("request", [](Requester* requester, nb::handle data) {

			// Release the GIL for the blocking call.
			nb::gil_scoped_release release;

			std::optional<std::string> result;

			if (nb::isinstance<nb::str>(data)) {
				result = requester->request(nb::cast<std::string>(data));
			}
			else if (nb::isinstance<nb::bytes>(data)) {

				nb::bytes b = nb::cast<nb::bytes>(data);
				result = requester->request(std::string(b.c_str(), b.size()));
			}
			else {
				throw nb::type_error("Expected str or bytes");
			}

			// Acquire the GIL for security.
			nb::gil_scoped_acquire acquire;

			std::optional<nb::bytes> bytesResult;
			if (result.has_value()) {
				const std::string& result1 = result.value();
				bytesResult = nb::bytes(result1.c_str(), result1.size());
			}
			return bytesResult;
		})
		.def("request", [](Requester* requester, nb::handle data1, nb::handle data2) {

			// Release the GIL for the blocking call.
			nb::gil_scoped_release release;

			std::optional<std::string> result;

			if (nb::isinstance<nb::str>(data1) and nb::isinstance<nb::str>(data2)) {
				result = requester->request(nb::cast<std::string>(data1), nb::cast<std::string>(data2));
			}
			else if (nb::isinstance<nb::bytes>(data1) and nb::isinstance<nb::bytes>(data2)) {

				nb::bytes b1 = nb::cast<nb::bytes>(data1);
				nb::bytes b2 = nb::cast<nb::bytes>(data2);
				result = requester->request(std::string(b1.c_str(), b1.size()), std::string(b2.c_str(), b2.size()));
			}
			else {
				throw nb::type_error("Expected str or bytes");
			}

			// Acquire the GIL for security.
			nb::gil_scoped_acquire acquire;

			std::optional<nb::bytes> bytesResult;
			if (result.has_value()) {
				const std::string& result1 = result.value();
				bytesResult = nb::bytes(result1.c_str(), result1.size());
			}
			return bytesResult;
		})
		.def("requestString", nb::overload_cast<const std::string&>(&Requester::request), "message"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("requestString", nb::overload_cast<const std::string&, const std::string&>(&Requester::request), "messagePart1"_a, "messagePart2"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("cancel", &Requester::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &Requester::isCanceled)
		.def("hasTimedout", &Requester::hasTimedout)
		.def("setPinged", &Server::setPinged)
		.def("isPinged", &Server::isPinged)
		.def("ping", &Requester::ping)
		.def("__str__", &Requester::toString, nb::call_guard<nb::gil_scoped_release>());

	///////////////////////////////////////////////////////////////////////////
	// coms basic
	auto cbm = cm.def_submodule("basic", "Communication patterns basic module");

	nb::class_<basic::Request>(cbm, "Request")
		.def("getRequesterEndpoint", &basic::Request::getRequesterEndpoint)
		.def("get", [](basic::Request* request) {
				auto result = request->get();
				return nb::bytes(result.c_str(), result.size());
			})
		.def("getString", &basic::Request::get)
		.def("getFirstPart", [](basic::Request* request) {
				auto result = request->getFirstPart();
				return nb::bytes(result.c_str(), result.size());
			 })
		.def("getSecondPart", [](basic::Request* request) {
				auto result = request->getSecondPart();
				return nb::bytes(result.c_str(), result.size());
			 })
		.def("reply", [](basic::Request& request, nb::handle data) {
							if (nb::isinstance<nb::str>(data)) {
								request.reply(nb::cast<std::string>(data));
							}
							else if (nb::isinstance<nb::bytes>(data)) {

								nb::bytes b = nb::cast<nb::bytes>(data);
								request.reply(std::string(b.c_str(), b.size()));
							}
							else {
								throw nb::type_error("Expected str or bytes");
							}
						}, "response"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("connectToRequester", &basic::Request::connectToRequester, "options"_a = 0, "timeout"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("__str__", &basic::Request::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<basic::Responder>(cbm, "Responder")
		.def_static("create", &basic::Responder::create, "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &basic::Responder::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &basic::Responder::isReady)
		.def("terminate", &basic::Responder::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &basic::Responder::isTerminated)
		.def("getName", &basic::Responder::getName)
		.def("cancel", &basic::Responder::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &basic::Responder::isCanceled)
		.def("receive", &basic::Responder::receive, nb::call_guard<nb::gil_scoped_release>())
		.def("__str__", &basic::Responder::toString, nb::call_guard<nb::gil_scoped_release>());


	///////////////////////////////////////////////////////////////////////////
	// coms basic
	auto cmm = cm.def_submodule("multi", "Communication patterns multi module");

	nb::class_<multi::Request>(cmm, "Request")
		.def("getRequesterEndpoint", &multi::Request::getRequesterEndpoint)
		.def("get", [](multi::Request* request) {
				auto result = request->get();
				return nb::bytes(result.c_str(), result.size());
			})
		.def("getString", &multi::Request::get)
		.def("getFirstPart", [](multi::Request* request) {
				auto result = request->getFirstPart();
				return nb::bytes(result.c_str(), result.size());
			})
		.def("getSecondPart", [](multi::Request* request) {
				auto result = request->getSecondPart();
				return nb::bytes(result.c_str(), result.size());
			})
		.def("reply", [](basic::Request& request, nb::handle data) {
							if (nb::isinstance<nb::str>(data)) {
								request.reply(nb::cast<std::string>(data));
							}
							else if (nb::isinstance<nb::bytes>(data)) {

								nb::bytes b = nb::cast<nb::bytes>(data);
								request.reply(std::string(b.c_str(), b.size()));
							}
							else {
								throw nb::type_error("Expected str or bytes");
							}
						}, "response"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("connectToRequester", &multi::Request::connectToRequester,	"options"_a = 0, "timeout"_a = 0, nb::call_guard<nb::gil_scoped_release>())
		.def("__str__", &multi::Request::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<multi::ResponderRouter>(cmm, "ResponderRouter")
		.def_static("create", &multi::ResponderRouter::create, "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &multi::ResponderRouter::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &multi::ResponderRouter::isReady)
		.def("terminate", &multi::ResponderRouter::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &multi::ResponderRouter::isTerminated)
		.def("setPollingTime", &multi::ResponderRouter::setPollingTime, "value"_a)
		.def("getName", &multi::ResponderRouter::getName)
		.def("cancel", &multi::ResponderRouter::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &multi::ResponderRouter::isCanceled)
		.def("run", &multi::ResponderRouter::run, nb::call_guard<nb::gil_scoped_release>())
		.def("__str__", &multi::ResponderRouter::toString, nb::call_guard<nb::gil_scoped_release>());

	nb::class_<multi::Responder>(cmm, "Responder")
		.def_static("create", &multi::Responder::create, "name"_a, nb::call_guard<nb::gil_scoped_release>())
		.def("init", &multi::Responder::init, nb::call_guard<nb::gil_scoped_release>())
		.def("isReady", &multi::Responder::isReady)
		.def("terminate", &multi::Responder::terminate, nb::call_guard<nb::gil_scoped_release>())
		.def("isTerminated", &multi::Responder::isTerminated)
		.def("cancel", &multi::Responder::cancel, nb::call_guard<nb::gil_scoped_release>())
		.def("isCanceled", &multi::Responder::isCanceled)
		.def("receive", &multi::Responder::receive, nb::call_guard<nb::gil_scoped_release>())
		.def("__str__", &multi::Responder::toString, nb::call_guard<nb::gil_scoped_release>());

}

