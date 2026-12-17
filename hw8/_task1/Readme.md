# Домашнее задание к занятию "Работа с БД"

## Result

![alter](./images/0.png)

![alter](./images/1.png)

![alter](./images/2.png)

### To create table "film"

```

CREATE TABLE public.film (
        film_id int8 GENERATED ALWAYS AS IDENTITY NOT NULL,
        title varchar NULL,
        description varchar NULL,
        release_year smallint NULL,
        language_id smallint NULL,
        original_language_id smallint NULL,
        rental_duration smallint NULL,
        rental_rate money NULL,
        length smallint NULL,
        replacement_cost money NULL,
        rating int NULL,
        last_update date NULL,
        special_features varchar NULL,
        fulltext varchar NULL
);

-- Column comments

COMMENT ON COLUMN public.film.film_id IS 'ИД записи';
COMMENT ON COLUMN public.film.title IS 'название фильма';
COMMENT ON COLUMN public.film.description IS 'описание фильма';
COMMENT ON COLUMN public.film.release_year IS 'год выпуска';
COMMENT ON COLUMN public.film.language_id IS 'язык фильма, внешний ключ(ВК)';
COMMENT ON COLUMN public.film.original_language_id IS 'оригинальный язык фильма, ВК';
COMMENT ON COLUMN public.film.rental_duration IS 'доступная продолжительность аренды фильма, дней';
COMMENT ON COLUMN public.film.rental_rate IS 'цена в $ за день';
COMMENT ON COLUMN public.film.length IS 'продолжительность фильма, мин';
COMMENT ON COLUMN public.film.replacement_cost IS 'цена замены фильма';
COMMENT ON COLUMN public.film.rating IS 'возрастной рейтинг фильма;';
COMMENT ON COLUMN public.film.last_update IS 'служебная информация, последнее обновление записи';
COMMENT ON COLUMN public.film.special_features IS 'дополнительные особенности фильма';
COMMENT ON COLUMN public.film.fulltext IS 'ключевые особенности фильма';


```

```

INSERT INTO public.film (
    title, 
    description, 
    release_year, 
    language_id, 
    original_language_id, 
    rental_duration, 
    rental_rate, 
    length, 
    replacement_cost, 
    rating, 
    last_update, 
    special_features, 
    fulltext
) VALUES 
(
    'Москва слезам не верит', 
    'Классическая мелодрама о трёх подругах, приехавших покорять Москву.', 
    1979, 1, 1, 7, 2.99::money, 148, 19.99::money, 16, '2023-01-01', 
    'За кадром, Трейлер', 
    'Москва слезам не верит мелодрама Оскар'
),
(
    'Ирония судьбы, или С лёгким паром!', 
    'Новогодняя комедия о том, как москвич случайно оказался в Ленинграде.', 
    1975, 1, 1, 5, 1.99::money, 184, 14.99::money, 12, '2023-01-01', 
    'Комментарии, Трейлер', 
    'Ирония судьбы новогодняя комедия Рязанов'
),
(
    'Операция «Ы» и другие приключения Шурика', 
    'Советская комедия, состоящая из трёх новелл о приключениях студента Шурика.', 
    1965, 1, 1, 5, 1.99::money, 95, 12.99::money, 6, '2023-01-01', 
    'Удаленные сцены, Трейлер', 
    'Операция Ы Шурик комедия Гайдай'
),
(
    'Служебный роман', 
    'Лирическая комедия о романе начальницы и её подчиненного.', 
    1977, 1, 1, 7, 2.49::money, 159, 16.99::money, 12, '2023-01-01', 
    'За кадром', 
    'Служебный роман комедия Рязанов'
),
(
    'Белое солнце пустыни', 
    'Советский истерн о красноармейце Сухове и спасении гарема.', 
    1969, 1, 1, 5, 1.99::money, 85, 14.99::money, 12, '2023-01-01', 
    'Трейлер', 
    'Белое солнце пустыни истерн Сухов'
),
(
    'Война и мир', 
    'Масштабная экранизация романа Льва Толстого.', 
    1967, 1, 1, 7, 3.99::money, 422, 24.99::money, 12, '2023-01-01', 
    'За кадром, Комментарии', 
    'Война и мир Толстой эпопея Бондарчук'
),
(
    'Собачье сердце', 
    'Экранизация повести Булгакова о превращении собаки в человека.', 
    1988, 1, 1, 7, 2.49::money, 136, 17.99::money, 16, '2023-01-01', 
    'Комментарии, Удаленные сцены', 
    'Собачье сердце Булгаков фантастика'
),
(
    'Кин-дза-дза!', 
    'Фантастическая трагикомедия о приключениях землян на другой планете.', 
    1986, 1, 1, 7, 2.99::money, 135, 18.99::money, 12, '2023-01-01', 
    'За кадром, Трейлер', 
    'Кин-дза-дза фантастика Данелия'
),
(
    'Афоня', 
    'Лирическая комедия о жизни сантехника Афони.', 
    1975, 1, 1, 5, 1.99::money, 87, 13.99::money, 12, '2023-01-01', 
    'Трейлер', 
    'Афоня комедия Данелия'
),
(
    'Солярис', 
    'Философская фантастика по роману Станислава Лема.', 
    1972, 1, 1, 7, 2.99::money, 167, 19.99::money, 12, '2023-01-01', 
    'Комментарии', 
    'Солярис Лем Тарковский фантастика'
);

```



