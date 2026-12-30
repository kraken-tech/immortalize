[This repo and the documentation is still a work in progress]

There are 3 things needed to reduce COW events in python

- immortalizing all python objects in the master process space (specifically, making the cpython python object refcount headers unwritiable)
- freezing all garbage collection for objects in the master space (making gc header unwriteable)
- and making all the small object memory pools cpython allocates in the master process, unwritable


Despite the name of the repo, it does not currently include any immortalization functionality
and currently houses just seal_pages(). It makes all small object python memory pools unavailable for writing to reduce COW events


Usage: `immortalize.seal_pages()`

Best used in conduction with gc.freeze() and immortalization

e.g

0. process starts
1. loads python code objects

before forking:

  2. gc.didable() & gc.collect()
  3. gc.freeze()
  4. (not available in this repo currently but you want to immortalize all python object gc headers and ref count headers)
  5. immortalize.seal_pages()

fork() then turn gc back on(gc.enable())

child processes will now not be able to access the small object page pools the parent process made. The python small object allocator allocated 4 pages before per page pool size, by not allowing the child process to touch these pages, it won't touch pages where master python objects reside

this means, there will be some holes in memory in the master pool space. however this is much smaller than the triggering of thousands of COW events child processes would trigger (where a whole 4kib is copied in linux even if a new python object only needed something like 100 bytes, for example)
