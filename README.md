*Vacuum Cleaner World (AI Agent Design)*

This project implements an extended version of the classic Vacuum Cleaner World from Artificial Intelligence: A Modern Approach. The environment is a partially observable 10×10 maze where an autonomous agent must clean rooms while managing energy consumption.

Unlike the basic version, the agent does not know the map in advance and uses a bump sensor instead of a location sensor. Dirt increases probabilistically over time, making the environment dynamic and uncertain.

The goal of the agent is to:

Minimize the sum of squared dirt levels across all rooms over a fixed period.

Minimize total energy consumption.

The system is modular, consisting of:

Agent module (design and decision-making logic)

Environment module (maze and dirt dynamics)

Evaluator module (performance measurement)

Random number generator (controlled randomness for fair evaluation)

GUI module (visual simulation interface)

This project focuses on designing and evaluating intelligent agents, such as reflex or model-based agents, in a dynamic and partially observable environment.
