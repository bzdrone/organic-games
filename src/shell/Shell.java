import java.io.*;
import java.util.*;

import javax.swing.*;
import java.awt.event.*;
import java.awt.*;

class Option {
    Option(String n, String v) {
	name = n;
	value = v;
    }
    String name;
    String value;
}

class OptionsStream extends PrintStream {
    OptionsStream(String name) throws java.io.FileNotFoundException
    {
	super(new FileOutputStream(name));
    }
}

class Options {
    static LinkedList options = new LinkedList();
    static String curSection = "!!!";

    static void Set(String name, String value) {
	// look for variable
	int i;
	for (i = 0; i < options.size(); ++i) {
	    Option option = (Option)options.get(i);
	    if (option.name == name)
		break;
	}
	// create option
	Option option = new Option(name, value);
	if (i == options.size()) {
	    // create if not found
	    options.add(option);
	} else {
	    // replace
	    options.add(i, option);
	}
    }

    static void Save(String name) {
	String fName = name + ".ini";
	OptionsStream f;
	try {
	    f = new OptionsStream(fName);
	} catch (java.io.FileNotFoundException e) {
	    return;
	}
	String prefix = name + "/";
	for (int i = 0; i < options.size(); ++i) {
	    Option option = (Option)options.get(i);
	    if (option.name.indexOf(name) == 0) {
		Write(f, option);
	    }
	}
	f.close();
	curSection = "!!!";
    }

    static void Write(PrintStream f, Option o) {
	String name = o.name;
	String value = o.value;
	int start = name.indexOf("/") + 1;
	int end = name.indexOf("/", start);
	String section = name.substring(start, end);
	if (!section.equals(curSection)) {
	    curSection = section;
	    f.println("[" + curSection + "]");
	}
	name = name.substring(end + 1);
	f.println(name + " = \"" + value + "\"");
    }
}

class ShellFrame extends JFrame {
    JButton exitButton;
    JButton playButton;

    static void Quit() {
	Options.Save("splash");
	System.exit(0);
    }

    class CloseHandler extends WindowAdapter {
	public void windowClosing(WindowEvent e) {
	    System.exit(0);
	}
    }

    class ActionHandler implements ActionListener {
	public void actionPerformed(ActionEvent e) {
	    if (e.getSource() == exitButton) {
		Options.Set("splash/request/action", "quit");
		Quit();
	    } else if (e.getSource() == playButton) {
		Options.Set("splash/request/action", "play");
		Quit();
	    }
	}
    }

    ShellFrame() {
	setSize(320, 240);
	Container c = getContentPane();
	c.setLayout(new FlowLayout());
	addWindowListener(new CloseHandler());

	playButton = new JButton("play");
	exitButton = new JButton("exit");

	ActionHandler actionHandler = new ActionHandler();
	playButton.addActionListener(actionHandler);
	exitButton.addActionListener(actionHandler);

	c.add(playButton);
	c.add(exitButton);
    }
}

class Shell {
	public static void main(String args[]) {
		JFrame frame = new ShellFrame();
		frame.setVisible(true);
	}
}
