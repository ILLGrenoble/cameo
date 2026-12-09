package eu.ill.cameo;

import static org.junit.Assert.assertEquals;

import org.junit.Test;

import eu.ill.cameo.common.strings.CLIEndpointParser;
import eu.ill.cameo.common.strings.EndpointWithProxy;

public class TestEndpointParser {

	private void check(EndpointWithProxy endpoint, String address, int port, int proxyPort) {
		assertEquals(address, endpoint.getEndpoint().getAddress());
		assertEquals(port, endpoint.getEndpoint().getPort());
		assertEquals(proxyPort, endpoint.getProxyPort());
	}
	
	@Test
	public void testEndpoint() {
		
		String defaultHost = "localhost";
		int defaultPort = 7001;
		int defaultProxyPort = 10001;
		
		CLIEndpointParser endpointParser = new CLIEndpointParser(defaultHost, defaultPort, defaultProxyPort);
		
		EndpointWithProxy endpoint;
				
		endpoint = endpointParser.parse("gamma35");
		check(endpoint, "gamma35", defaultPort, 0);
				
		endpoint = endpointParser.parse("11333");
		check(endpoint, defaultHost, 11333, 0);
				
		endpoint = endpointParser.parse("11333:10000");
		check(endpoint, defaultHost, 11333, 10000);
		
		endpoint = endpointParser.parse(":7163");
		check(endpoint, defaultHost, 7163, 0);
		
		endpoint = endpointParser.parse(":");
		check(endpoint, defaultHost, defaultPort, 0);
		
		endpoint = endpointParser.parse("gamma35:7163");
		check(endpoint, "gamma35", 7163, 0);
		
		endpoint = endpointParser.parse("172.168.19.90:7163");
		check(endpoint, "172.168.19.90", 7163, 0);
		
		endpoint = endpointParser.parse("::");
		check(endpoint, defaultHost, defaultPort, defaultProxyPort);
		
		endpoint = endpointParser.parse("::10000");
		check(endpoint, defaultHost, defaultPort, 10000);
		
		endpoint = endpointParser.parse(":11333:10000");
		check(endpoint, defaultHost, 11333, 10000);
		
		endpoint = endpointParser.parse("gamma35:7163:10000");
		check(endpoint, "gamma35", 7163, 10000);
		
		endpoint = endpointParser.parse("gamma35::10000");
		check(endpoint, "gamma35", defaultPort, 10000);
		
		endpoint = endpointParser.parse("gamma35::");
		check(endpoint, "gamma35", defaultPort, defaultProxyPort);
		
		endpoint = endpointParser.parse(":7163:");
		check(endpoint, defaultHost, 7163, defaultProxyPort);
		
		endpoint = endpointParser.parse("tcp://gamma35:7163:10000");
		check(endpoint, "gamma35", 7163, 10000);
	}
}