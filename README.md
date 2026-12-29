[not currently published on any package manager]


Makes all small object python memory pools unavailable for writing to reduce COW events

Best used in conduction with gc.freeze() and immortalization(of python object headers)

e.g

0. process starts
1. loads python code objects

before forking:

1. gc.collect()
2. gc.freeze()
3. (not available in this repo currently but you want to immortalize all python object gc headers and ref count headers)
4. immortalize.seal_pages()

fork()

child processes will not be able to access the small object page pools the parent process made
