package eu.ill.cameo.console;

import static org.junit.Assert.assertEquals;

import org.junit.Test;

import eu.ill.cameo.common.strings.EndpointWithProxy;

public class TestEndpointParser {

	@Test
	public void testEndpoint() {
		
		EndpointWithProxy endpoint = EndpointParser.parse("11333");
		assertEquals("localhost", endpoint.getEndpoint().getAddress());
		assertEquals(11333, endpoint.getEndpoint().getPort());
		assertEquals(0, endpoint.getProxyPort());
		
		endpoint = EndpointParser.parse("11333:10000");
		assertEquals("localhost", endpoint.getEndpoint().getAddress());
		assertEquals(11333, endpoint.getEndpoint().getPort());
		assertEquals(10000, endpoint.getProxyPort());
		
		endpoint = EndpointParser.parse("gamma35:7163");
		assertEquals("gamma35", endpoint.getEndpoint().getAddress());
		assertEquals(7163, endpoint.getEndpoint().getPort());
		assertEquals(0, endpoint.getProxyPort());
		
		endpoint = EndpointParser.parse("172.168.19.90:7000");
		assertEquals("172.168.19.90", endpoint.getEndpoint().getAddress());
		assertEquals(7000, endpoint.getEndpoint().getPort());
		assertEquals(0, endpoint.getProxyPort());
		
		endpoint = EndpointParser.parse("gamma35:7163:10000");
		assertEquals("gamma35", endpoint.getEndpoint().getAddress());
		assertEquals(7163, endpoint.getEndpoint().getPort());
		assertEquals(10000, endpoint.getProxyPort());
		
		endpoint = EndpointParser.parse("gamma35::10000");
		assertEquals("gamma35", endpoint.getEndpoint().getAddress());
		assertEquals(7000, endpoint.getEndpoint().getPort());
		assertEquals(10000, endpoint.getProxyPort());
		
		endpoint = EndpointParser.parse("tcp://gamma35:7163:10000");
		assertEquals("gamma35", endpoint.getEndpoint().getAddress());
		assertEquals(7163, endpoint.getEndpoint().getPort());
		assertEquals(10000, endpoint.getProxyPort());
	}
}