-- Keep a log of any SQL queries you execute as you solve the mystery.
-- IMPORTANT INFO: The theft took place on July 28, 2024 and it took place on Humphrey Street.

-- First, I will try to understand this database and translate it to a more easy visualization version at
-- https://www.canva.com/design/DAGkJDgjanM/UOiuT7vMhA9r-I5dLkgAJw/edit
.schema



-- Now I will gather more info from seeing the description of what happened on July 28, 2024 on Humphrey Street
SELECT id, description FROM crime_scene_reports WHERE year = '2024' AND month = '7' AND day = '28' AND street = 'Humphrey Street';
-- INFO GATHERED:
-- | 295 | Theft of the CS50 duck took place at 10:15am at the Humphrey Street bakery. Interviews were conducted today with three
-- witnesses who were present at the time – each of their interview transcripts mentions the bakery.
-- | 297 | Littering took place at 16:36. No known witnesses.



-- With this info, I think I should look at the interviews with the three witnesses that were mentioned on the description of the report
SELECT id, name, transcript FROM interviews WHERE year = '2024' AND month = '7' AND day = '28' AND transcript LIKE '%bakery%';
-- INFO GATHERED:
-- | 161 | Ruth    | Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away.
-- If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.
-- | 162 | Eugene  | I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery,
-- I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.
-- | 163 | Raymond | As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard
-- the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other
-- end of the phone to purchase the flight ticket.

-- INSIGTHS:
-- There was much usefull info on those interviews. Worth of note:
-- Thief got into a car in the bakery parking lot 10 minutes after the thef(look security footage / bakery_security_logs );
-- Thief got money on an ATM transaction before 10:15am at Leggett Street (look transactions and bank accounts);
-- Thief called someone after the thef to bougth tickets to the earliest flight out of Fiftyville tomorrow(July, 29, 2024), the person on
-- the call purchacased (look phone call, transactions and flights);



-- I will start checking the ATM transactions before 10:15am at Leggett Street
SELECT id, account_number, amount FROM atm_transactions
 WHERE year = '2024' AND month = '7' AND day = '28' AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw' ORDER BY amount;
 --INFO GATHERED:
-- +-----+----------------+--------+
-- | id  | account_number | amount |
-- +-----+----------------+--------+
-- | 264 | 28296815       | 20     |
-- | 288 | 25506511       | 20     |
-- | 313 | 81061156       | 30     |
-- | 336 | 26013199       | 35     |
-- | 246 | 28500762       | 48     |
-- | 267 | 49610011       | 50     |
-- | 266 | 76054385       | 60     |
-- | 269 | 16153065       | 80     |
-- +-----+----------------+--------+

-- INSIGTHS: If the interviewed Eugene said the truth, now I have 8 suspects that I must investigate, and,
-- unfortunately, I can't filter the transaction for before 10:15am.



-- Knowing those account numbers, I will get the name of those people and after this I will try to relate them with the info of the other witnesses.
SELECT name, bank_accounts.account_number, amount
  FROM people JOIN bank_accounts, atm_transactions
    ON people.id = bank_accounts.person_id AND atm_transactions.account_number = bank_accounts.account_number
 WHERE atm_transactions.year = '2024' AND atm_transactions.month = '7' AND atm_transactions.day = '28'
 AND atm_transactions.atm_location = 'Leggett Street' AND atm_transactions.transaction_type = 'withdraw'
 ORDER BY name;
 --INFO GATHERED:
-- +---------+----------------+--------+
-- |  name   | account_number | amount |
-- +---------+----------------+--------+
-- | Benista | 81061156       | 30     |
-- | Brooke  | 16153065       | 80     |
-- | Bruce   | 49610011       | 50     |
-- | Diana   | 26013199       | 35     |
-- | Iman    | 25506511       | 20     |
-- | Kenny   | 28296815       | 20     |
-- | Luca    | 28500762       | 48     |
-- | Taylor  | 76054385       | 60     |
-- +---------+----------------+--------+

-- INSIGTHS: Now I have the names of my 8 suspects. I will now try to see what I can get from the car in the bakery
-- parking lot 10 minutes after the thef info and I will try to relate the names that I will get there with my suspects.

-- So, Ruth said that sometime within ten minutes of the theft, she saw the thief get into a car in the bakery parking
-- lot and drive away, so I will look at the security footage of the bakery.
SELECT id, minute, license_plate FROM bakery_security_logs
 WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit';
  --INFO GATHERED:
-- | id  | minute | license_plate |
-- +-----+--------+---------------+
-- | 260 | 16     | 5P2BI95       |
-- | 261 | 18     | 94KL13X       |
-- | 262 | 18     | 6P58WS2       |
-- | 263 | 19     | 4328GD8       |
-- | 264 | 20     | G412CB7       |
-- | 265 | 21     | L93JTIZ       |
-- | 266 | 23     | 322W7JE       |
-- | 267 | 23     | 0NTHK55       |
-- +-----+--------+---------------+

-- INSIGTHS: Hmm, some license plates, that is nice. If what Ruth said is truth, now I have 8 suspect plates to investigate, let's see the owners of those cars.



-- I will now relate those license plates to the people in the data base in order to get some names
SELECT * FROM people WHERE license_plate IN (
    SELECT license_plate FROM bakery_security_logs
     WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit') ORDER BY name;
  --INFO GATHERED:                                                              TABLE FOR TRYING TO RELATE SUSPECTS
-- +--------+---------+----------------+-----------------+---------------+  -- +---------+----------------+--------+
-- |   id   |  name   |  phone_number  | passport_number | license_plate |  -- |  name   | account_number | amount |
-- +--------+---------+----------------+-----------------+---------------+  -- +---------+----------------+--------+
-- | 243696 | Barry   | (301) 555-4174 | 7526138472      | 6P58WS2       |  -- | Benista | 81061156       | 30     |
-- | 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |  -- | Brooke  | 16153065       | 80     |
-- | 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |  -- | Bruce   | 49610011       | 50     |
-- | 396669 | Iman    | (829) 555-5269 | 7049073643      | L93JTIZ       |  -- | Diana   | 26013199       | 35     |
-- | 560886 | Kelsey  | (499) 555-9472 | 8294398571      | 0NTHK55       |  -- | Iman    | 25506511       | 20     |
-- | 467400 | Luca    | (389) 555-5198 | 8496433585      | 4328GD8       |  -- | Kenny   | 28296815       | 20     |
-- | 398010 | Sofia   | (130) 555-0289 | 1695452385      | G412CB7       |  -- | Luca    | 28500762       | 48     |
-- | 221103 | Vanessa | (725) 555-4692 | 2963008352      | 5P2BI95       |  -- | Taylor  | 76054385       | 60     |
-- +--------+---------+----------------+-----------------+---------------+  -- +---------+----------------+--------+



-- So, instead of trying to relate these two tables manually, I will use a query to find names that appears in both of them
SELECT name, phone_number, passport_number, license_plate, account_number
  FROM people JOIN bank_accounts ON people.id = bank_accounts.person_id
 WHERE license_plate IN (
    SELECT license_plate FROM bakery_security_logs
     WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit')
 AND bank_accounts.account_number IN (
    SELECT account_number FROM atm_transactions
     WHERE year = '2024' AND month = '7' AND day = '28'
     AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw')
     ORDER BY name;
  --INFO GATHERED:
-- +-------+----------------+-----------------+---------------+----------------+
-- | name  |  phone_number  | passport_number | license_plate | account_number |
-- +-------+----------------+-----------------+---------------+----------------+
-- | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       | 49610011       |
-- | Diana | (770) 555-1861 | 3592750733      | 322W7JE       | 26013199       |
-- | Iman  | (829) 555-5269 | 7049073643      | L93JTIZ       | 25506511       |
-- | Luca  | (389) 555-5198 | 8496433585      | 4328GD8       | 28500762       |
-- +-------+----------------+-----------------+---------------+----------------+

-- INSIGTHS: If everything is right, that really narrows the number of suspects, and with these phone number I can check the info
-- gave by the witness Raymond anbout the phone call that the thief made.



-- Now I will try to know more about phone calls with duration of less than a minute after the thief left the bakery
SELECT id, caller, receiver, duration FROM phone_calls WHERE year = '2024' AND month = '7' AND day = '28' AND duration < 60;
  --INFO GATHERED:
-- +-----+----------------+----------------+----------+
-- | id  |     caller     |    receiver    | duration |
-- +-----+----------------+----------------+----------+
-- | 221 | (130) 555-0289 | (996) 555-8899 | 51       |
-- | 224 | (499) 555-9472 | (892) 555-8872 | 36       |
-- | 233 | (367) 555-5533 | (375) 555-8161 | 45       |
-- | 251 | (499) 555-9472 | (717) 555-1342 | 50       |
-- | 254 | (286) 555-6063 | (676) 555-6554 | 43       |
-- | 255 | (770) 555-1861 | (725) 555-3243 | 49       |
-- | 261 | (031) 555-6622 | (910) 555-3251 | 38       |
-- | 279 | (826) 555-1652 | (066) 555-9701 | 55       |
-- | 281 | (338) 555-6650 | (704) 555-2131 | 54       |
-- +-----+----------------+----------------+----------+

-- INSIGTHS: I can now compare caller numbers with suspect numbers.



-- Now I will do a query to compare the numbers of the suspects with the numbers of the callers and probably narrow even more the number of suspects
SELECT * FROM people JOIN bank_accounts ON people.id = bank_accounts.person_id
 WHERE license_plate IN (
    SELECT license_plate FROM bakery_security_logs
     WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit')
 AND bank_accounts.account_number IN (
    SELECT account_number FROM atm_transactions
     WHERE year = '2024' AND month = '7' AND day = '28'
     AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw')
 AND phone_number IN (SELECT caller FROM phone_calls WHERE year = '2024' AND month = '7' AND day = '28' AND duration < 60);
  --INFO GATHERED:
-- +-------+----------------+-----------------+---------------+----------------+
-- | name  |  phone_number  | passport_number | license_plate | account_number |
-- +-------+----------------+-----------------+---------------+----------------+
-- | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       | 49610011       |
-- | Diana | (770) 555-1861 | 3592750733      | 322W7JE       | 26013199       |
-- +-------+----------------+-----------------+---------------+----------------+

-- INSIGTHS: NOW THAT IS GOOD, with only two suspects, the things will probably be easier. I should look at the passengers on the earliests fligths out of Fiftyville at July 29, 2024.
-- But to do that I will need to know who received the caller of the suspect



-- Now I will see who got an fligth out of Fiftyville on july, 29, 2024
SELECT * FROM passengers WHERE passport_number IN (
    SELECT passport_number FROM people JOIN bank_accounts ON people.id = bank_accounts.person_id
    WHERE license_plate IN (
        SELECT license_plate FROM bakery_security_logs
        WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit')
    AND bank_accounts.account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = '2024' AND month = '7' AND day = '28'
        AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw')
    AND phone_number IN (SELECT caller FROM phone_calls WHERE year = '2024' AND month = '7' AND day = '28' AND duration < 60));
  --INFO GATHERED:
-- +-----------+-----------------+------+
-- | flight_id | passport_number | seat |
-- +-----------+-----------------+------+
-- | 18        | 3592750733      | 4C   |
-- | 24        | 3592750733      | 2C   |
-- | 36        | 5773159633      | 4A   |
-- | 54        | 3592750733      | 6C   |
-- +-----------+-----------------+------+



-- With those passport numbers, I can do a query to compare those passports to the passports of the suspects and then find out the name of this filthy thief!
SELECT name, people.passport_number, flight_id FROM people JOIN passengers ON people.passport_number = passengers.passport_number WHERE people.passport_number IN (
    SELECT passport_number FROM people JOIN bank_accounts ON people.id = bank_accounts.person_id
    WHERE license_plate IN (
        SELECT license_plate FROM bakery_security_logs
        WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit')
    AND bank_accounts.account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = '2024' AND month = '7' AND day = '28'
        AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw')
    AND phone_number IN (SELECT caller FROM phone_calls WHERE year = '2024' AND month = '7' AND day = '28' AND duration < 60))
ORDER BY name;
  --INFO GATHERED:
-- +-------+-----------------+-----------+
-- | name  | passport_number | flight_id |
-- +-------+-----------------+-----------+
-- | Bruce | 5773159633      | 36        |
-- | Diana | 3592750733      | 18        |
-- | Diana | 3592750733      | 24        |
-- | Diana | 3592750733      | 54        |
-- +-------+-----------------+-----------+

 -- INSIGTHS: Well, that wasn't so usefull, but okay, I can check the id of the fligths



 -- With this, I will now check which of those fligths was on july, 29, 2024
 SELECT flights.id AS flight_id, name AS suspect_passenger, year, month, day, hour, minute
   FROM flights JOIN people, passengers ON people.passport_number = passengers.passport_number AND flights.id = passengers.flight_id  WHERE flights.id IN (
    SELECT flight_id FROM people JOIN passengers ON people.passport_number = passengers.passport_number WHERE people.passport_number IN (
    SELECT passport_number FROM people JOIN bank_accounts ON people.id = bank_accounts.person_id
    WHERE license_plate IN (
        SELECT license_plate FROM bakery_security_logs
        WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit')
    AND bank_accounts.account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = '2024' AND month = '7' AND day = '28'
        AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw')
    AND phone_number IN (SELECT caller FROM phone_calls WHERE year = '2024' AND month = '7' AND day = '28' AND duration < 60)))
AND year = '2024' AND month = '7' AND day = '29' AND origin_airport_id IN (
    SELECT id FROM airports
    WHERE city = 'Fiftyville')
AND people.passport_number IN (
    SELECT passport_number FROM people JOIN bank_accounts ON people.id = bank_accounts.person_id
    WHERE license_plate IN (
        SELECT license_plate FROM bakery_security_logs
        WHERE year = '2024' AND month = '7' AND day = '28' AND hour = '10' AND minute > '15' AND MINUTE < '25' AND activity = 'exit')
    AND bank_accounts.account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = '2024' AND month = '7' AND day = '28'
        AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw')
    AND phone_number IN (SELECT caller FROM phone_calls WHERE year = '2024' AND month = '7' AND day = '28' AND duration < 60))
ORDER BY name;
  --INFO GATHERED:
-- +-----------+-------------------+------+-------+-----+------+--------+
-- | flight_id | suspect_passenger | year | month | day | hour | minute |
-- +-----------+-------------------+------+-------+-----+------+--------+
-- | 36        | Bruce             | 2024 | 7     | 29  | 8    | 20     |
-- | 18        | Diana             | 2024 | 7     | 29  | 16   | 0      |
-- +-----------+-------------------+------+-------+-----+------+--------+

 -- INSIGTHS: So it looks like both suspets took a fligth on this day, but, as Raymond said, the thif took the earliest flight out of Fiftyville, so the thief is BRUCE.



-- So, I still need to find where did Bruce went, let's try to use this flight id to find out
SELECT * FROM airports
WHERE id = (SELECT destination_airport_id FROM flights WHERE year = '2024' AND month = '7' AND day = '29' AND hour = '8' AND minute = '20');
  --INFO GATHERED:
-- +----+--------------+-------------------+---------------+
-- | id | abbreviation |     full_name     |     city      |
-- +----+--------------+-------------------+---------------+
-- | 4  | LGA          | LaGuardia Airport | New York City |
-- +----+--------------+-------------------+---------------+

 -- INSIGTHS: Now I know that Bruce escaped to New York City, I just need to find who helped him and this case will be concluded with success.



-- So, let's look at the people who received calls from the suspect and the call was on the right day and with the right amount of time
SELECT name AS caller_name, caller AS caller_number, receiver AS receiver_number
FROM people JOIN phone_calls ON people.phone_number = phone_calls.caller
WHERE name = 'Bruce' AND year = '2024' AND month = '7' AND day = '28' AND duration < '60';


   --INFO GATHERED:
-- +-------------+----------------+-----------------+
-- | caller_name | caller_number  | receiver_number |
-- +-------------+----------------+-----------------+
-- | Bruce       | (367) 555-5533 | (375) 555-8161  |
-- +-------------+----------------+-----------------+

-- INSIGTHS: Huh, that was easy, now with the number of the accomplice it won't be a problem to find out his name



-- Now let's use the receiver phone number to find his name and finnish this case
SELECT * FROM people WHERE phone_number = '(375) 555-8161';
   --INFO GATHERED:
-- +--------+-------+----------------+-----------------+---------------+
-- |   id   | name  |  phone_number  | passport_number | license_plate |
-- +--------+-------+----------------+-----------------+---------------+
-- | 864400 | Robin | (375) 555-8161 | NULL            | 4V16VO0       |
-- +--------+-------+----------------+-----------------+---------------+

-- CONCLUSION: And that's it, case closed, Bruce stole the Duck, Robin helped Bruce escape and Bruce escaped to New York City
