package eu.ill.cameo.common.strings;

import eu.ill.cameo.common.BadFormatException;

public class CLIEndpointParser {

	private int defaultPort;
	
	public CLIEndpointParser(int defaultPort) {
		this.defaultPort = defaultPort;
	}
	
	public EndpointWithProxy parse(String string) {
		
		String astring = string;
		if (string.startsWith("tcp://")) {
			astring = string.substring(6);
		}
		
		// Test <port>.
		try {
			int port = Integer.parseInt(astring);
			
			return new EndpointWithProxy("localhost", port, 0);
		}
		catch (Exception e) {
			// Continue.
		}
		
		String[] tokens = astring.split(":");
		
		// Test <port:proxy-port> or <host:port>
		if (tokens.length == 2) {
		
			try {
				int port = Integer.parseInt(tokens[0]);
				int proxyPort = Integer.parseInt(tokens[1]);
				
				return new EndpointWithProxy("localhost", port, proxyPort);
			}
			catch (Exception e) {
				// Continue.
			}

			// First token is the hostname or IP.
			try {
				int port = Integer.parseInt(tokens[1]);
				
				return new EndpointWithProxy(tokens[0], port, 0);
			}
			catch (Exception e) {
				// Continue.
			}
			
			throw new BadFormatException("Bad format for endpoint " + string);
		}
		
		if (tokens.length == 3) {
			
			if (tokens[1].equals("")) {
				try {
					int proxyPort = Integer.parseInt(tokens[2]);
					
					return new EndpointWithProxy(tokens[0], defaultPort, proxyPort);
				}
				catch (Exception e) {
					throw new BadFormatException("Bad format for endpoint " + string);
				}	
			}
			
			try {
				int port = Integer.parseInt(tokens[1]);
				int proxyPort = Integer.parseInt(tokens[2]);
				
				return new EndpointWithProxy(tokens[0], port, proxyPort);
			}
			catch (Exception e) {
				// Continue.
			}
		}
		
		return new EndpointWithProxy(string, defaultPort, 0);
	}
}
