import sys
import cameopy

this = cameopy.This
this.init(sys.argv)

numberOfTimes = 1 if len(sys.argv) < 3 else int(sys.argv[1])
useProxy = False if len(sys.argv) < 4 else (sys.argv[2] == "true") 

endpoint = "tcp://localhost:11000";
if useProxy:
    endpoint = "tcp://localhost:11000:12000";

server = cameopy.Server.create(endpoint)
server.init()

for i in range(numberOfTimes):    
    server.start("veryfastpy")

apps = server.connectAll("veryfastpy")
print(len(apps), "remaining apps")

for app in apps:
    app.waitFor()

server.terminate()
this.terminate()