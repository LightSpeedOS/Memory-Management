#include <LightLib.h>
#include "Functions.h"
#include "Struct.h"

auto main() -> int
{
	thread automate;
	Player p = {};

	startCheck(automate, p);

	while (true)
	{
		clear();

		cout << "[1] Check Values" << endl;
		cout << "[2] Edit Values" << endl;
		cout << "[3] Quit" << endl;
		space();

		cout << "> ";
		int mainOpt;
		cin >> mainOpt;

		if (input())
		{
			continue;
		}

		switch (mainOpt)
		{
		case CheckOpt:
			printStats(p);
			break;

		case EditOpt:
			editValues(p.health);
			break;

		case Exit:
			stopCheck(automate);
			return 0;
		}
	}
}