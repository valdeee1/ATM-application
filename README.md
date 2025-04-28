# TVT24SPL L03-ryhmän pankkiautomaattisovellus

Tästä reposta löytyy L03-ryhmän versio Ohjelmistokehityksen sovellusprojekti-kurssin pankkiautomaattisovelluksesta.

## Sovelluksen komponentit

- Käyttöliittymä tehty Qt - C++ (bank_automat)
- Node.js Express API (Backend)
- MySQL - tietokanta
- DLL-komponentti RFID:n lukemiseen

## Ominaisuudet / Tavoitteet

Sovelluksesta löytyvät seuraavat ominaisuudet:

 -  RFID-kortinlukijan integrointi toteutettu DLL-komponenttina
 -  Tietokanta, josta löytyy asiakkaan tiedot ja pin-koodi hashattuna
 -  CRUD-operaatiot kaikille tietokannan tauluille 
 -  Backend pyörii omassa linuxissa
 -  Käyttöliittymä:
    -  Käyttäjä pääsee kirjautumaan omalla pin-koodilla
    -  Käyttäjä pääsee katsomaan saldoaan
    -  Jos käyttäjä ei kirjoita pin-koodia 10 sekunnin sisällä, palataan takaisin aloitusnäyttöön
    -  Käyttäjä voi nostaa kerrallaan 20, 40, 50 tai 100 euroa
    -  Käyttäjä voi myös nostaa valitsemansa summan
    -  Kaksoiskortit, joilla on sekä credit- että debit ominaisuus
    -  Kun käyttäjä kirjautuu kaksoiskortilla, häneltä kysytään "debit vai credit?”
    -  Jos kortilla on vain debit ominaisuus tai vain credit ominaisuus, edellinen kysymys ohitetaan
    -  Tilitapahtumien selaus
    -  Tilitapahtumien selaus PREMIUM
    -  Uuden käyttäjän lisääminen suoraan sovelluksesta
    -  Näyttönäppäimistö
 -  Tilakaavio
 -  Käyttötapauskaavio

## Lisenssi

Projektin ohjelmistot ovat GPLv3-lisenssin käyttöehtojen alaisuudessa.

## Projektin posteri

<img src="docs/screenshot-poster.png" width="600">

## Tietokannan rakenne UML-malli

<img src="UML/er_kaavio.png" width="600">

## REST APIn toiminta UML
<img src="UML/rest_api_uml.png" width="600">

## Käyttötapauskaavio

<img src="UML/Käyttötapauskaavio.jpeg" width="600">

## Tilakaavio

<img src="UML/tilakaavio.png" width="600">




