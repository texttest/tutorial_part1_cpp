# ACME Startup

The Acme Service is the kind of program that runs on a server somewhere: when it starts, it initializes itself, runs some checks and then waits for connections. Like most services, it writes a log of what it's doing as it goes, so whoever looks after it can see that it started up properly.

This one only pretends to be a service: it logs the steps of starting up, and then stops. But its log output has something in common with the real thing, and that is what makes it interesting to test.

## Your task

Write a TextTest test that checks the service starts up properly. Run the program twice and compare the output. What would happen if you approved the output of one run, and then ran the test again? What could you tell TextTest so that the test passes every time it's run, but would still fail if the service started up differently?

See the [top-level README](../README.md) for how to build the program and start TextTest.
