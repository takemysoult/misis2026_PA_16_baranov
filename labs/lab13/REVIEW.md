# Лаба 13: замечание по тестам

Тест `TreeTests.EqualityChecksStructure` в `labs/lab13/tests/tests.cpp` падает, и ошибка в самом тесте, а не в `equal_trees`.

```cpp
insert_ordered(first, 2);   // строки 170-172
insert_ordered(first, 1);
insert_ordered(first, 3);
insert_ordered(second, 2);  // строки 173-175
insert_ordered(second, 3);
insert_ordered(second, 1);
Assert::IsFalse(equal_trees(first, second));   // строка 176
```

`insert_ordered` кладёт меньшие значения влево, большие вправо. Поэтому в обоих случаях получается одно и то же дерево: корень 2, слева 1, справа 3. Порядок вставки 1 и 3 на результат не влияет. Значит, у деревьев одинаковая структура и одинаковые значения, и `equal_trees` (`source.cpp`, строки 171-176) правильно возвращает `true`.

Исправление строки 176:

```cpp
Assert::IsTrue(equal_trees(first, second));
```

Чтобы тест проверял именно различие структуры, добавьте дерево с другой формой, например вставки 1, 2, 3 (цепочка вправо):

```cpp
tree* third = nullptr;
insert_ordered(third, 1);
insert_ordered(third, 2);
insert_ordered(third, 3);
Assert::IsFalse(equal_trees(first, third));
delete_tree(third);
```

Строка 177 (`equal_trees(first, nullptr)` даёт `false`) верна. После правки перезапустите весь набор тестов: перед сдачей стоит прогонять тесты на финальной версии кода.
