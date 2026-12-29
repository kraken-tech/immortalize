import immortalize


def allocate() -> list[object]:
    return [object() for _ in range(20_000)]


def pages(objects: list[object]) -> set[int]:
    return {id(obj) // 4096 for obj in objects}


def test_seal_pages() -> None:
    immortalize.seal_pages()

    old = allocate()
    del old[::2]

    immortalize.seal_pages()

    new = allocate()
    assert pages(old).isdisjoint(pages(new))

    del old[::2]

    new += allocate()
    assert pages(old).isdisjoint(pages(new))
