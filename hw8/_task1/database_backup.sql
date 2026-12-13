--
-- PostgreSQL database dump
--

\restrict 9IqVP4psRNMHnTCk1mNbgDZLBsZ6T459DNcjoa6h5jHmz116S3eg3IEzBdiIf33

-- Dumped from database version 12.22 (Debian 12.22-3.pgdg12+1)
-- Dumped by pg_dump version 18.7 (Debian 18.7-1.pgdg12+5)

SET statement_timeout = 0;
SET lock_timeout = 0;
SET idle_in_transaction_session_timeout = 0;
SET transaction_timeout = 0;
SET client_encoding = 'UTF8';
SET standard_conforming_strings = on;
SELECT pg_catalog.set_config('search_path', '', false);
SET check_function_bodies = false;
SET xmloption = content;
SET client_min_messages = warning;
SET row_security = off;

--
-- Name: public; Type: SCHEMA; Schema: -; Owner: postgres
--

-- *not* creating schema, since initdb creates it


ALTER SCHEMA public OWNER TO postgres;

SET default_tablespace = '';

SET default_table_access_method = heap;

--
-- Name: film; Type: TABLE; Schema: public; Owner: postgres
--

CREATE TABLE public.film (
    film_id bigint NOT NULL,
    title character varying,
    description character varying,
    release_year smallint,
    language_id smallint,
    original_language_id smallint,
    rental_duration smallint,
    rental_rate money,
    length smallint,
    replacement_cost money,
    rating integer,
    last_update date,
    special_features character varying,
    fulltext character varying
);


ALTER TABLE public.film OWNER TO postgres;

--
-- Name: COLUMN film.film_id; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.film_id IS 'ИД записи';


--
-- Name: COLUMN film.title; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.title IS 'название фильма';


--
-- Name: COLUMN film.description; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.description IS 'описание фильма';


--
-- Name: COLUMN film.release_year; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.release_year IS 'год выпуска';


--
-- Name: COLUMN film.language_id; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.language_id IS 'язык фильма, внешний ключ(ВК)';


--
-- Name: COLUMN film.original_language_id; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.original_language_id IS 'оригинальный язык фильма, ВК';


--
-- Name: COLUMN film.rental_duration; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.rental_duration IS 'доступная продолжительность аренды фильма, дней';


--
-- Name: COLUMN film.rental_rate; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.rental_rate IS 'цена в $ за день';


--
-- Name: COLUMN film.length; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.length IS 'продолжительность фильма, мин';


--
-- Name: COLUMN film.replacement_cost; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.replacement_cost IS 'цена замены фильма';


--
-- Name: COLUMN film.rating; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.rating IS 'возрастной рейтинг фильма;';


--
-- Name: COLUMN film.last_update; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.last_update IS 'служебная информация, последнее обновление записи';


--
-- Name: COLUMN film.special_features; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.special_features IS 'дополнительные особенности фильма';


--
-- Name: COLUMN film.fulltext; Type: COMMENT; Schema: public; Owner: postgres
--

COMMENT ON COLUMN public.film.fulltext IS 'ключевые особенности фильма';


--
-- Name: film_film_id_seq; Type: SEQUENCE; Schema: public; Owner: postgres
--

ALTER TABLE public.film ALTER COLUMN film_id ADD GENERATED ALWAYS AS IDENTITY (
    SEQUENCE NAME public.film_film_id_seq
    START WITH 1
    INCREMENT BY 1
    NO MINVALUE
    NO MAXVALUE
    CACHE 1
);


--
-- Data for Name: film; Type: TABLE DATA; Schema: public; Owner: postgres
--

COPY public.film (film_id, title, description, release_year, language_id, original_language_id, rental_duration, rental_rate, length, replacement_cost, rating, last_update, special_features, fulltext) FROM stdin;
1	Москва слезам не верит	Классическая мелодрама о трёх подругах, приехавших покорять Москву.	1979	1	1	7	$2.99	148	$19.99	16	2023-01-01	За кадром, Трейлер	Москва слезам не верит мелодрама Оскар
2	Ирония судьбы, или С лёгким паром!	Новогодняя комедия о том, как москвич случайно оказался в Ленинграде.	1975	1	1	5	$1.99	184	$14.99	12	2023-01-01	Комментарии, Трейлер	Ирония судьбы новогодняя комедия Рязанов
3	Операция «Ы» и другие приключения Шурика	Советская комедия, состоящая из трёх новелл о приключениях студента Шурика.	1965	1	1	5	$1.99	95	$12.99	6	2023-01-01	Удаленные сцены, Трейлер	Операция Ы Шурик комедия Гайдай
4	Служебный роман	Лирическая комедия о романе начальницы и её подчиненного.	1977	1	1	7	$2.49	159	$16.99	12	2023-01-01	За кадром	Служебный роман комедия Рязанов
5	Белое солнце пустыни	Советский истерн о красноармейце Сухове и спасении гарема.	1969	1	1	5	$1.99	85	$14.99	12	2023-01-01	Трейлер	Белое солнце пустыни истерн Сухов
6	Война и мир	Масштабная экранизация романа Льва Толстого.	1967	1	1	7	$3.99	422	$24.99	12	2023-01-01	За кадром, Комментарии	Война и мир Толстой эпопея Бондарчук
7	Собачье сердце	Экранизация повести Булгакова о превращении собаки в человека.	1988	1	1	7	$2.49	136	$17.99	16	2023-01-01	Комментарии, Удаленные сцены	Собачье сердце Булгаков фантастика
8	Кин-дза-дза!	Фантастическая трагикомедия о приключениях землян на другой планете.	1986	1	1	7	$2.99	135	$18.99	12	2023-01-01	За кадром, Трейлер	Кин-дза-дза фантастика Данелия
9	Афоня	Лирическая комедия о жизни сантехника Афони.	1975	1	1	5	$1.99	87	$13.99	12	2023-01-01	Трейлер	Афоня комедия Данелия
10	Солярис	Философская фантастика по роману Станислава Лема.	1972	1	1	7	$2.99	167	$19.99	12	2023-01-01	Комментарии	Солярис Лем Тарковский фантастика
\.


--
-- Name: film_film_id_seq; Type: SEQUENCE SET; Schema: public; Owner: postgres
--

SELECT pg_catalog.setval('public.film_film_id_seq', 10, true);


--
-- Name: SCHEMA public; Type: ACL; Schema: -; Owner: postgres
--

REVOKE USAGE ON SCHEMA public FROM PUBLIC;
GRANT ALL ON SCHEMA public TO PUBLIC;


--
-- Name: TABLE film; Type: ACL; Schema: public; Owner: postgres
--

GRANT SELECT,INSERT,REFERENCES,DELETE,TRIGGER,TRUNCATE,UPDATE ON TABLE public.film TO netology_usr_cpp;


--
-- Name: SEQUENCE film_film_id_seq; Type: ACL; Schema: public; Owner: postgres
--

GRANT SELECT,USAGE ON SEQUENCE public.film_film_id_seq TO netology_usr_cpp;


--
-- PostgreSQL database dump complete
--

\unrestrict 9IqVP4psRNMHnTCk1mNbgDZLBsZ6T459DNcjoa6h5jHmz116S3eg3IEzBdiIf33

