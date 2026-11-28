#pragma once
#include "Struct.h"
#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <functional>
#include <random>

using namespace std;

mutex memLock;
extern atomic<bool> running = false;

void memoryCheck(const string& variableName, auto& variable)
{
	auto variableSnapshot = variable;

	while (running)
	{

		if (variableSnapshot != variable)
		{
			{
				lock_guard<mutex> lock(memLock);
				cout << variableName << " has been changed " << variableSnapshot << " -> " << variable << " (new)" << endl;
				variableSnapshot = variable;
			}
		}
		this_thread::sleep_for(chrono::milliseconds(250));
	}
}

void startCheck(thread& automate, Player& p)
{
	running = true;

	automate = thread(memoryCheck<int>, "Health", std::ref(p.health));
}

void stopCheck(thread& automate)
{
	running = false;

	if (automate.joinable())
	{
		automate.join();
	}
}

void printStats(Player& p)
{
	clear();

	cout << "Health: " << p.health << endl;

	getKey();
}

int returnNumber(int min, int max)
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dis(min, max);
	return dis(gen);
}

void editValues(auto& variable)
{
	{
		lock_guard<mutex>lock(memLock);
		variable = returnNumber(10, 250);
	}
}