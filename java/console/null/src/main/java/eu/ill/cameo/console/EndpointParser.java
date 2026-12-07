package eu.ill.cameo.console;

import eu.ill.cameo.common.BadFormatException;
import eu.ill.cameo.common.strings.EndpointWithProxy;

public class EndpointParser {

	static final int DEFAULT_PORT = 7000;
	
	static EndpointWithProxy parse(String string) {
		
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
					
					return new EndpointWithProxy(tokens[0], DEFAULT_PORT, proxyPort);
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
		
		return new EndpointWithProxy(string, DEFAULT_PORT, 0);
	}
}
