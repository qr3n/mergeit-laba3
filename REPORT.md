# Лабораторная работа №3. Логическое разделение классов

## Архитектура

```mermaid
flowchart LR
    Console --> ProductHandler["Обработчик товарных команд"]
    ProductHandler --> OrderHandler["Обработчик команд заказа"]
    OrderHandler --> InfoHandler["Обработчик справки, просмотра и настроек"]
    ProductHandler --> Command["Объект Command с разобранными параметрами"]
    OrderHandler --> Command
    InfoHandler --> Command
    Command --> ShopFacade
    ShopFacade --> Inventory
    ShopFacade --> OrderMediator
    ShopFacade --> ShopSettings
    ShopFacade --> OrderManager
    Inventory --> ProductFactory
    Inventory --> Warehouse
    Warehouse --> WarehouseIterator
    Warehouse --> Product
    Product --> ProductType
    OrderMediator --> Inventory
    OrderMediator --> ShopSettings
    OrderMediator --> OrderManager
    OrderManager -->|владеет| Order
    Order -->|Observer| OrderManager
    Order --> OrderLine
    Order --> Discount
    Order --> DeliveryProxy
    DeliveryProxy --> Delivery
```

- **Facade.** `ShopFacade` принимает операции магазина, передает работу складу, посреднику и менеджеру. Сумму, массу и скидки рассчитывают классы заказа, строки и стратегии.
- **Mediator.** `OrderMediator` проверяет все строки, передает менеджеру подготовленный заказ со стратегиями и фиксирует резервы после успешной регистрации. Для отправки и отмены он проверяет связанные складские позиции до смены статуса и затем применяет подготовленное изменение остатка. При оплате менеджер обеспечивает учет через подписку на заказ.
- **Command.** `ActionCommand` хранит действие и типизированные параметры. Все команды выполняются методом `execute`. Действия магазина проходят через фасад, вывод оформляет `ShopView`. Отмена - операция над конкретным заказом.
- **Chain of Responsibility.** Три экземпляра `CommandHandler` отвечают за группы команд. Узел либо создает команду, либо передает ввод следующему. Параметры проверяются до выполнения. Список синтаксиса для `help` строится из записей цепочки.

## Адаптации предыдущих работ

| Было | Адаптация | Причина | Сохраненный сценарий |
| --- | --- | --- | --- |
| №1. Фабрики `SmartphoneFactory`, `LaptopFactory`, `TShirtFactory`, `JacketFactory`, `MilkFactory`, `BreadFactory` и иерархия товара | Один полиморфный `Product` хранит цену, остаток, имя и общий `ProductType` для пары «категория, масса» | Согласовать иерархию №1 с Flyweight №2 | Все фабрики, типы товаров, клонирование, ID и общие неизменяемые атрибуты |
| №1. `Warehouse`, `clone()`, правило пяти и итератор | Используются два экземпляра склада. У позиции добавлен резерв. Копия склада сохраняет физическое количество и ID, а резерв относится к исходному складу и его заказам | Поддержать перенос и независимые складские снимки | Поиск, глубокое копирование, перемещение, range-for и проверка вместимости |
| №1 и №2. Разные представления цены и веса | Единые `Price` в копейках и `Weight` в граммах | Совместить расчеты и точно проверить пороги веса и округление | Цена и масса склада, агрегация строк, тарифы и проценты |
| №2. Копия товара в заказе, операции над составом | `OrderLine` хранит ID, заказанное количество и снимок цены и массы. Акция добавляет бесплатную строку с кружкой весом 0,300 кг | Отделить состав и сумму заказа от изменяемого склада | Черновики, перегрузки операций над заказом, расчет суммы и все четыре акции |
| №2. `OrderManager`, `OrderEvent` и Observer | Сохранились подписка и переходы. Добавлена отмена из `paid` с полным возвратом. События учитывают факты оплаты, возврата и освобождения лимита | Согласовать отмену и статистику с резервом | Лимиты, подписка и отписка, единственная оплата, оборот за период и баланс |
| №2. `DeliveryProxy` и три стратегии | Кеш использует регион и точную массу в граммах. Прокси проверяет доступность перед обращением к кешу. Смена доступности очищает кеш | Сохранить тариф и воспроизвести отказ при отправке | Курьер 500 ₽ до 20 кг в `local`, почта 200 ₽ до 10 кг в обоих регионах, бесплатный самовывоз в обоих регионах |

Оборот за период в API менеджера включает оплаты, которые прошли в полуинтервале `[from, until)` и по которым к моменту отчета не зарегистрирован возврат. В активные заказы входят `pending`, `paid` и `shipped`. Сумма фиксируется при создании по ценам позиций, тарифу, освобождению от платы за доставку и скидке 10% согласно выбранным акциям. Кешбэк 5% начисляется от суммы оплаты.

## Демонстрация

Каждый блок выполняется в отдельном запуске `./build/shop` с пустым складом и нумерацией ID с единицы.

| Сценарий | Что проверить |
| --- | --- |
| Создание, оплата, доставка | Из трех товаров доступны один и зарезервированы два. Повторный заказ и уменьшение физического остатка на два отклоняются. После двух изменений каталожной цены в заказе остаются 1000 ₽ за единицу и 2250 ₽ к оплате. Повторная оплата отклонена. После доставки физический остаток равен одному, активных заказов нет, оборот 2250 ₽, кешбэк 112,50 ₽. |
| Многопозиционный заказ и отмена | Недостаток и отсутствующий ID во второй строке не затрагивают первую. Перенос и удаление зарезервированной позиции отклоняются. Повторная неоплаченная отмена не меняет остаток. Оплаченный заказ на 600,50 ₽ имеет подарочную строку и кешбэк 30,03 ₽. После его отмены оборот и баланс равны нулю, зарегистрированы одна оплата и один возврат. Освобожденный товар можно перенести, увеличить его остаток до пяти, уменьшить до нуля и удалить. |
| Доставка и ошибки ввода | Курьер недоступен в `remote`, у почты действует предел 10 кг. Оплаченный заказ с временно отключенной почтой остается `paid` с резервом. После включения почты отправка списывает единицу, подтверждение завершает заказ. Демонстрация также проверяет лишний десятичный разряд, неизвестный ID и неизвестную команду. |

### Создание, оплата, доставка

```text
show settings
add product main smartphone "Учебный телефон" 1000.00 3 1.000
show products main
create order main "Анна Петрова" local courier percent,cashback 1:2
show products main
show statistics "Анна Петрова"
create order main "Анна Петрова" local courier none 1:2
change quantity main 1 -2
set price main 1 1200.00
confirm payment 1
confirm payment 1
set price main 1 1300.00
show orders 1
ship order 1
confirm delivery 1
show products main
show statistics "Анна Петрова"
exit
```

### Многопозиционный заказ и отмена

```text
add product main bread "Хлеб" 500.00 3 1.000
add product main milk "Молоко" 100.50 1 0.900
create order main Борис local courier none 1:2
create order main Борис local pickup none 1:1 2:2
create order main Борис local pickup none 1:1 999:1
show products main
move product main 1 branch
remove product main 1
cancel order 1
cancel order 1
show products main
create order main Борис local courier free-delivery,gift,cashback 1:1 2:1
confirm payment 2
show statistics Борис
cancel order 2
cancel order 2
show statistics Борис
show products main
move product main 1 branch
change quantity branch 1 +2
show products branch
change quantity branch 1 -5
show products branch
remove product branch 1
show products
exit
```

### Доставка и ошибки ввода

```text
help
show products
add product branch laptop "Учебный ноутбук" 3000.95 3 6.250
create order branch Ирина remote courier none 1:1
create order branch Ирина remote post none 1:2
create order branch Ирина remote post none 1:1
ship order 1
confirm payment 1
set delivery post off
ship order 1
show orders
show products branch
set delivery post on
ship order 1
confirm delivery 1
show products branch
show orders 1
show statistics
set price branch 1 10.999
confirm payment 99
show nonsense
exit
```

`WarehouseTests` повторяет проверки фабрик, копирования, перемещения, поиска и итератора №1. `OrderTests` продолжает проверки акций, наблюдателей и доставки №2, включая промах и попадание в кеш. `ShopTests` проверяет сквозные переходы, неизменность снимка, повторные действия, откаты при нехватке товара и переполнении, смену доступности доставки и обработку ввода.
