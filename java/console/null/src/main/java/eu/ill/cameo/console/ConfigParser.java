/*
 * CAMEO
 *
 * Copyright 2015 Institut Laue-Langevin
 *
 * Licensed under BSD 3-Clause and GPL-v3 as described in license files.
 * You may not use this work except in compliance with the Licences.
 *
 */

package eu.ill.cameo.console;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.HashMap;

import org.tomlj.Toml;
import org.tomlj.TomlParseResult;

class ConfigParser {

	private final static String CONFIG_DIR = ".cameo";
	private final static String CONFIG_FILE = "console.toml";
	private final static String DEFAULT_SECTION = "default";
	private final static String HOST = "host";
	private final static String TIMEOUT = "timeout";
	private final static String SERVER_PORT = "server_port";
	private final static String PROXY_PORT = "proxy_port";
	
	private final static String DEFAULT_HOST_VALUE = "localhost";
	private final static long DEFAULT_TIMEOUT_VALUE = 0;
	private final static long DEFAULT_SERVER_PORT_VALUE = 7000;
	private final static long DEFAULT_PROXY_PORT_VALUE = 10000;
	
	private HashMap<String, String> defaultStringValues = new HashMap<String, String>();
	private HashMap<String, Long> defaultLongValues = new HashMap<String, Long>();
	
	private TomlParseResult configResult;
	
	private String key(String section, String key) {
		return section + "." + key;
	}
			
	public ConfigParser() {
		
		defaultStringValues.put(key(DEFAULT_SECTION, HOST), DEFAULT_HOST_VALUE);
		defaultLongValues.put(key(DEFAULT_SECTION, TIMEOUT), DEFAULT_TIMEOUT_VALUE);
		defaultLongValues.put(key(DEFAULT_SECTION, SERVER_PORT), DEFAULT_SERVER_PORT_VALUE);
		defaultLongValues.put(key(DEFAULT_SECTION, PROXY_PORT), DEFAULT_PROXY_PORT_VALUE);
	}

	public void parse() {
		
		String userHome = System.getProperty("user.home");
		Path source = Paths.get(userHome, CONFIG_DIR, CONFIG_FILE);
		
		// Check existence of the config file.
		if (!Files.exists(source)) {
			return;
		}
		
		// Parse the file.
		try {
			configResult = Toml.parse(source);
		}
		catch (IOException e) {
			System.err.println("Cannot parse configuration file " + source);
		}
	}
	
	public String getString(String section, String key) {
		if (configResult != null) {
			try {
				return configResult.getString(key(section, key));
			}
			catch (Exception e) {
				return defaultStringValues.get(key(section, key));
			}
		}
		return defaultStringValues.get(key(section, key));
	}
	
	public long getLong(String section, String key) {
		if (configResult != null) {
			try {
				return configResult.getLong(section + "." + key);
			}
			catch (Exception e) {
				return defaultLongValues.get(key(section, key));
			}
		}
		return defaultLongValues.get(key(section, key));
	}
}