use Socket;

LoadOptions();

$firewall = $initial{"default", "firewall"};
$gateway = $initial{"default", "gateway"};

print "firewall: $firewall\n";
print "gateway: $gateway\n";

@moveServers = ();

my $proto = getprotobyname('tcp');
my $port = 8080;

socket(serverSock, PF_INET, SOCK_STREAM, $proto) || die "socket: $!";
setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, pack("l", 1)) ||
	die "setsockopt: $!";
bind(serverSock, sockaddr_in($port, INADDR_ANY)) || die "bind: $!";
listen(serverSock, SOMAXCONN) || die "listen: $!";

while (1) {
	print "waiting for connection\n";
	$paddr = accept(clientSock, serverSock);
	my ($port, $iaddr) = sockaddr_in($paddr);
	my $addr = inet_ntoa($iaddr);
        my $name = gethostbyaddr($iaddr, AF_INET);
	print "connection from $name:$addr\n";
	if (defined($line = <clientSock>)) {
		@line = split(' ', $line);
		if ($line[0] =~ /^add/) {
			DoAdd((@line, inet_ntoa($iaddr)));
		}
		if ($line[0] =~ /^list/) {
			DoList(@line);
		}
	}
	print clientSock "done\n";
	close clientSock;
	DoClean();
}

sub DoList {
	my ($list, $type) = @_;
	print "listing\n";
	foreach (@moveServers) {
		my ($game, $host, $port) = split(":", $_);
		if ($game eq $type) {
			print clientSock "$host:$port\n";
		}
	}
}

sub DoAdd {
	my ($add, $game, $port, $host) = @_;
	print "host is on the private net\n" if ($host =~ /192\.168\.1/);
	if ($host eq $gateway)
	{
		$host = $firewall;
	}
	print "adding $host:$port\n";
	my $entry = join(":", ($game, $host, $port));
	@moveServers = (@moveServers, $entry);
}

sub DoClean {
	my $offset = 0;
	foreach (@moveServers) {
		my ($game, $host, $port) =  split(":", $_);
		print "checking $host:$port\n";
		socket(checkSock, PF_INET, SOCK_STREAM, $proto) || next;
		my $iaddr = inet_aton($host);
		my $paddr = sockaddr_in($port, $iaddr);
		if (!connect(checkSock, $paddr)) {
			print "removing\n";
			close(checkSock);
			splice(@moveServers, $offset, 1);
			last;
		}
		print checkSock "list\n";
		close(checkSock);
		++$offset;
	}
}

# from http://www.cs.vu.nl.invalid/~user-removed/documents/libero/lrlang2.htm
sub LoadOptions {
    open (INI, "options.ini") || return;
    while (<INI>) {
        chop;                           #   Remove trailing newline
        #   [SectionName] followed by optional comment
        if (/^\s*\[(\w+)\]\W*(#.*)?$/) {
            ($section = $1) =~ tr/A-Z/a-z/;
        }
        #   Keyword=Value followed by optional comment
        if (/^\W*(\w+)=("[^"]*"|\w+)\W*(#.*)?$/) {
            ($keyword = $1) =~ tr/A-Z/a-z/;
            ($value = $2) =~ s/"//g;    #   Remove any quotes
            $initial {$section, $keyword} = $value;
        }
    }
    close (INI);
}

