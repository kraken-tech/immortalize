Makes all small object python memory pools unavailable for writing to reduce COW events

Best used in conduction with gc.freeze() and immortalization(of python object headers)

e.g

process starts
loads app

before forking, run

gc.collect()
gc.freeze()
(not available in this repo currently but you want to immortalize all python object gc headers and ref count headers)
immortalize.seal_pages()
