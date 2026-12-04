// Public Domain code written by Drone <uubp@earthlink.net>

import java.io.*;
import java.net.*;
import java.util.*;

class StringList extends ArrayList {
}

public class ServiceServer {
	private static StringList moveServers = new StringList();
	
	private static final long cleanDelay = (3 * 1000);
	private static long nextClean = System.currentTimeMillis() + cleanDelay;
	
    private static void Trace(String line) {
		System.out.println(line);
    }
	
	private static void Clean(StringList servers) {
		for (int i = 0; i < servers.size(); ++i) {
			String server = (String)moveServers.get(i);
			int offset = server.indexOf(":");
			String host = server.substring(0, offset);
			String port = server.substring(offset + 1);
			Trace("checking host(" + host + ") port(" + port + ")");
			try {
				Socket sock = new Socket(host, Integer.parseInt(port));
				PrintStream out = new PrintStream(sock.getOutputStream());
				out.println("list");
				sock.close();
			} catch (IOException e) {
				servers.remove(i);
				Trace("removed");
				--i;
			}
		}
	}

	// clean out old servers
	private static void DoClean() {
		long thisTime = System.currentTimeMillis();
		if (thisTime < nextClean)
			return;
		nextClean = thisTime + cleanDelay;
		Trace("Cleaning");
		Clean(moveServers);
	}

	// list servers of a requested type
    private static void DoList(String line, PrintStream out) {
		Trace("listing " + line);
		StringTokenizer tokens = new StringTokenizer(line);
		try {
			// skip where
			tokens.nextToken();
			// get service name
			String token = tokens.nextToken();
			Trace(token);
			if (token.equals("MoveServer.1")) {
				for (int i = 0; i < moveServers.size(); ++i) {
					String server = (String)moveServers.get(i);
					out.println(server);
				}
			}
		} catch (NoSuchElementException e) {
			Trace("no such element exeception");
		}
    }
	
	// add a server
    private static void DoAdd(String line, PrintStream out) {
		Trace("adding " + line);
		StringTokenizer tokens = new StringTokenizer(line);
		try {
			// skip add
			tokens.nextToken();
			// get service name
			String serviceName = tokens.nextToken();
			Trace(serviceName);
			if (serviceName.indexOf("MoveServer.1") == 0) {
				String port = tokens.nextToken();
				String host = tokens.nextToken();
				String hostInfo = host + ":" + port;
				Trace(hostInfo);
				moveServers.add(hostInfo);
			}
		} catch (NoSuchElementException e) {
			Trace("no such element exeception");
		}
    }
	
    public static void main(String args[]) {
		Trace("ServiceServer serving");
		try {
			ServerSocket serverSock = new ServerSocket(8080);
			Trace("socket addr " + serverSock.getLocalPort());
			while (true) {
				Socket sock = serverSock.accept();
				String addr = sock.getInetAddress().toString();
				Trace("Accepting connection from " + addr);
				PrintStream out = new PrintStream(sock.getOutputStream());
				InputStreamReader reader = new InputStreamReader(sock.getInputStream());
				BufferedReader in = new BufferedReader(reader);
				String line = in.readLine();
				if (line.indexOf("list") == 0) {
					DoList(line, out);
				} else if (line.indexOf("add") == 0) {
					int i = addr.indexOf('/');
					addr = addr.substring(i + 1);
					DoAdd(line + " " + addr, out);
				}
				out.println("done");
				sock.close();
				Trace("connection closed");
				DoClean();
			}
		} catch (IOException e) {
		}
		try {
			byte line[] = new byte[256];
			System.in.read(line);
		} catch (IOException e) {
		}
    }
}
