# Use the console

The console application is called with *cmo*.
First argument is optionally the endpoint or an implicit endpoint using the *-e* option.
Then the command among the following: *start*, *exec*, *connect*, *stop*, *kill*, *help*, *endpoint*, *server*, *version*, *list*, *ports*.
And then the arguments passed to the command.

## Help

Help command shows:
```
Usage: cmo <server options> [command] <command options>
[server options]
  -e, --endpoint [endpoint]    Define the server endpoint. Full endpoint is tcp://host:server_port.
                               Short endpoints host:server_port or tcp://host or host are valid.
                               To define the server endpoint through a cameo proxy, use the full endpoint with proxy tcp://host:server_port:proxy_port.
                               Compact endpoints can be defined which use default values.
                               Default values for host, server_port and proxy_port are defined in the file $HOME/.cameo/console.toml.
                               Default default values are localhost, 7000 and 10000.
                               Endpoint 7163 means tcp://localhost:7163, 7163:10000 means tcp://localhost:7163:10000, gamma:7163 means tcp://gamma:7163, gamma::10000 means tcp://gamma:7000:10000.
  -a, --app [name]             Define the application name.

[commands]
  start [name] <args>          Start the application with name.
  exec <options> [name] <args> Start the application with name and blocks until its termination. Output streams are displayed.
    [options]
    -m, --mute                 Disable the input stream.
    -q, --quiet                Disable the output stream.
    -S, --no-stop-handler      Disable the stop handler.
  connect <options> [name]     Connect the application with name.
    [options]
    -s, --start                Start the application if it is not already executing.
    -m, --mute                 Disable the input stream.
    -q, --quiet                Disable the output stream.
    -S, --no-stop-handler      Disable the stop handler.
  connect <options> [id]       Connect the application with id.
    [options]
    -m, --mute                 Disable the input stream.
    -q, --quiet                Disable the output stream.
    -S, --no-stop-handler      Disable the stop handler.
  stop [name]                  Stop the application with name. Kill the application if the stop timeout is reached.
  stop [id]                    Stop the application with id. Kill the application if the stop timeout is reached.
  kill [name]                  Kill the application with name.
  kill [id]                    Kill the application with id.

[display commands]
  help                         Display the help.
  endpoint                     Display the server endpoint.
  server                       Display the server endpoint and version.
  version <options>            Display the server version.
    [options]
    -c, --console              Display the console version.
  list                         Display the available applications.
  ports                        Display the application ports.
  apps <name>                  Display all the started applications.

[exit in exec, connect]
  ctrl+c                       Kill the application only in exec and quit.
  S, shift+s enter             Stop the application if the stop handler is enabled (default) and quit.
  Q, shift+q enter             Quit without killing the application.
```

### Examples

```
cmo exec subpubjava pubjava
cmo kill subpubjava
cmo -a subpubjava exec pubjava
cmo -e tcp://localhost:7000 -a subpubjava exec pubjava
cmo -e tcp://localhost:7000 connect -s subpubjava
```

## Console settings and compact endpoints

Some default settings can be defined in the file *.cameo/console.toml* in your home directory.
Example of file:


```
[default]
host = "localhost"
server_port = 7163
proxy_port = 12000
timeout = 2000
```

The default host, server base port, proxy port and timeout can defined.
If not defined, the default default values are:

Variable    | Default value
------------|--------------
host        | "localhost", can also be an IP
server_port | 7000
proxy_port  | 10000
timeout     | 0 i.e. no timeout

These values are used to define compact extended (or not) endpoints.  
A CAMEO endpoint is *tcp://host:server_port*.  
A CAMEO extended endpoint is *tcp://host:server_port:proxy_port*.

To define your endpoint (extended or not), the *tcp://* prefix can be removed.
Then if you don't specify *host* or *server_port* or *proxy_port*, the default value is used.

The CAMEO_SERVER environment variable can be defined however it is now deprecated.


### Examples

We suppose default values are "localhost", 7000, 10000.

Compact endpoint           | Endpoint 
---------------------------|---------
`gamma35`                 | `tcp://gamma35:7000`
`11333`                   | `tcp://localhost:11333`
`11333:12000`            | `tcp://localhost:11333:12000` 
`:7163`                   | `tcp://localhost:7163`
`:`                       | `tcp://localhost:7000`
`gamma35:7163`           | `tcp://gamma35:7163`
`172.168.19.90:7163`     | `tcp://172.168.19.90:7163`
`::`                       | `tcp://localhost:7000:10000`
`::12000`                 | `tcp://localhost:7000:12000`
`:11333:12000`            | `tcp://localhost:11333:12000`
`gamma35:7163:12000`     | `tcp://gamma35:7163:12000`
`gamma35::12000`         | `tcp://gamma35:7000:12000`
`gamma35::`               | `tcp://gamma35:7000:10000`
`:7163:`                  | `tcp://localhost:7163:10000`

