# TVT24SPL L03-ryhmän pankkiautomaattisovellus

Tästä reposta löytyy L03-ryhmän versio Ohjelmistokehityksen sovellusprojekti-kurssin pankkiautomaattisovelluksesta.

## Sovelluksen komponentit

- Käyttöliittymä tehty Qt - C++ (bank_automat)
- Node.js Express API (Backend)
- MySQL - tietokanta
- DLL-komponentti RFID:n lukemiseen

## Ominaisuudet / Tavoitteet

Sovelluksen lopulliseen versioon kuuluvat ominaisuudet:

 - [x] RFID-kortinlukijan integrointi toteutettu DLL-komponenttina
 - [x] Tietokanta, josta löytyy asiakkaan tiedot ja pin-koodi hashattuna
 - [x] CRUD-operaatiot kaikille tietokannan tauluille 
 - [x] Backend pyörii omassa linuxissa
 - [ ] Käyttöliittymä:
    - [x] Käyttäjä pääsee kirjautumaan omalla pin-koodilla
    - [x] Käyttäjä pääsee katsomaan saldoaan
    - [x] Jos käyttäjä ei kirjoita pin-koodia 10 sekunnin sisällä, palataan takaisin aloitusnäyttöön
    - [x] Käyttäjä voi nostaa kerrallaan 20, 40, 50 tai 100 euroa
    - [x] Käyttäjä voi myös nostaa valitsemansa summan
    - [x] Kaksoiskortit, joilla on sekä credit- että debit ominaisuus
    - [x] Kun käyttäjä kirjautuu kaksoiskortilla, häneltä kysytään "debit vai credit?”
    - [x] Jos kortilla on vain debit ominaisuus tai vain credit ominaisuus, edellinen kysymys ohitetaan
    - [x] Tilitapahtumien selaus
    - [x] Tilitapahtumien selaus PREMIUM
    - [x] Uuden käyttäjän lisääminen suoraan sovelluksesta
    - [x] Näyttönäppäimistö
 - [x] Tilakaavio
 - [x] Käyttötapauskaavio
## Tietokannan rakenne UML-malli

<img src="UML/er_kaavio.png" width="600">

## REST APIn toiminta UML
<img src="UML/rest_api_uml.png" width="600">

## Käyttötapauskaavio

<img src="UML/Käyttötapauskaavio.jpeg" width="600">

## Tilakaavio

<img src="UML/tilakaavio.png" width="600">




