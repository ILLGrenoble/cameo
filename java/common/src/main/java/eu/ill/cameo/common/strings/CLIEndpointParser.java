package eu.ill.cameo.common.strings;

import java.util.ArrayList;
import java.util.List;

import eu.ill.cameo.common.BadFormatException;

public class CLIEndpointParser {

	private String defaultHost;
	private int defaultPort = 0;
	private int defaultProxyPort = 0;
	
	public CLIEndpointParser() {
	}
	
	public CLIEndpointParser(String defaultHost, int defaultPort, int defaultProxyPort) {
		this.defaultHost = defaultHost;
		this.defaultPort = defaultPort;
		this.defaultProxyPort = defaultProxyPort;
	}
	
	private List<String> split(String endpoint) {
		List<String> tokens = new ArrayList<String>();
		
		int pos1 = endpoint.indexOf(':');
		if (pos1 == -1) {
			tokens.add(endpoint);
			return tokens;
		}
		else {
			tokens.add(endpoint.substring(0, pos1));
		}
		
		int pos2 = endpoint.indexOf(':', pos1 + 1);
		if (pos2 == -1) {
			tokens.add(endpoint.substring(pos1 + 1));
			return tokens;
		}
		else {
			tokens.add(endpoint.substring(pos1 + 1, pos2));
			tokens.add(endpoint.substring(pos2 + 1));
		}
		return tokens;
	}
	
	public EndpointWithProxy parse(String string) {
		
		String astring = string;
		if (string.startsWith("tcp://")) {
			astring = string.substring(6);
		}
		
		List<String> tokens = split(astring);
		
//		System.out.println("********* " + astring);
//		System.out.println("tokens " + tokens.size());
//		for (String t : tokens) {
//			System.out.println("token>" + t + "<");
//		}
		
		if (tokens.size() == 1) {
			try {
				int port = Integer.parseInt(tokens.get(0));
				
				return new EndpointWithProxy(defaultHost, port, 0);
			}
			catch (Exception e) {
			}
			
			return new EndpointWithProxy(tokens.get(0), defaultPort, 0);
		}
		
		if (tokens.size() == 2) {
			
			try {
				int port = Integer.parseInt(tokens.get(0));
				int proxyPort = Integer.parseInt(tokens.get(1));
				
				return new EndpointWithProxy(defaultHost, port, proxyPort);
			}
			catch (Exception e) {
			}
			
			String address = (tokens.get(0).isEmpty() ? defaultHost : tokens.get(0));
			int port;
			if (tokens.get(1).isEmpty()) {
				port = defaultPort;
			}
			else {
				try {
					port = Integer.parseInt(tokens.get(1));
				}
				catch (Exception e) {
					throw new BadFormatException("Bad format for endpoint " + string);
				}
			}
			return new EndpointWithProxy(address, port, 0);
		}
		
		if (tokens.size() == 3) {
			String address = (tokens.get(0).isEmpty() ? defaultHost : tokens.get(0));
			int port;
			if (tokens.get(1).isEmpty()) {
				port = defaultPort;
			}
			else {
				try {
					port = Integer.parseInt(tokens.get(1));
				}
				catch (Exception e) {
					throw new BadFormatException("Bad format for endpoint " + string);
				}
			}
			int proxyPort;
			if (tokens.get(2).isEmpty()) {
				proxyPort = defaultProxyPort;
			}
			else {
				try {
					proxyPort = Integer.parseInt(tokens.get(2));
				}
				catch (Exception e) {
					throw new BadFormatException("Bad format for endpoint " + string);
				}
			}
			return new EndpointWithProxy(address, port, proxyPort);
		}
		
		throw new BadFormatException("Bad format for endpoint " + string);		
	}
}
