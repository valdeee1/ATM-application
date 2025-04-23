const express = require('express');
const router = express.Router();
const addClient = require('../models/addclient_model');

router.post('/addfullclient', function(request, response){
    const newClient = {
        etunimi: request.body.etunimi,
        sukunimi: request.body.sukunimi,
        osoite: request.body.osoite,
        puhelinnumero: request.body.puhelinnumero,
        pinkoodi: request.body.pinkoodi,
        sarjanumero: request.body.sarjanumero,
        ptilisaldo: request.body.ptilisaldo,
        ltilisaldo: request.body.ltilisaldo,
        luottoraja: request.body.luottoraja
    };
    console.log(newClient);
    addClient.addFullClient(newClient, function(err, result) {
        if (err) {
            console.log(err);
            response.json(err.sqlState);    
        } else {
            response.send("success");
            response.send("success");
        }
    });
}
);

router.post('/addpankkiclient', function(request, response){
    const newClient = {
        etunimi: request.body.etunimi,
        sukunimi: request.body.sukunimi,
        osoite: request.body.osoite,
        puhelinnumero: request.body.puhelinnumero,
        pinkoodi: request.body.pinkoodi,
        sarjanumero: request.body.sarjanumero,
        ptilisaldo: request.body.ptilisaldo
    };
    console.log(newClient);
    addClient.addPankkiClient(newClient, function(err, result) {
        if (err) {
            console.log(err.sqlState);
            response.json(err.sqlState);
        } else {
            console.log(result);
            response.send("success");
        }
    });
} 
);

router.post('/addluottoclient', function(request, response){
    const newClient = {
        etunimi: request.body.etunimi,
        sukunimi: request.body.sukunimi,
        osoite: request.body.osoite,
        puhelinnumero: request.body.puhelinnumero,
        pinkoodi: request.body.pinkoodi,
        sarjanumero: request.body.sarjanumero,
        ltilisaldo: request.body.ltilisaldo,
        luottoraja: request.body.luottoraja
    };
    console.log(newClient);
    addClient.addLuottoClient(newClient, function(err, result) {
        if (err) {
            console.log(err.sqlState);
            response.json(err.sqlState);
        } else {
            response.send("success");
        }
    });
}
);
module.exports = router;
