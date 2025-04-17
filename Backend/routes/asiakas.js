const express = require('express');
const router = express.Router();
const asiakas = require('../models/asiakas_model');

router.get('/',function(request, response){
    asiakas.getAll(function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result);
        }
    })
});

router.get('/:id',function(request, response){
    asiakas.getById(request.params.id,function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result[0]);
        }
    })
});

router.post('/',function(request, response){
    asiakas.add(request.body, function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});

router.put('/:id',function(request, response){
    asiakas.update(request.params.id, request.body, function(err,result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});

router.delete('/:id',function(request, response){
    asiakas.delete(request.params.id, function(err, result){
        if(err){
            response.json(err);
        }
        else{
            response.json(result.affectedRows);
        }
    })
});

    router.post('/addFullClient',
        function(request, response) {
            if(request.body.etunimi && request.body.sukunimi && request.body.osoite && request.body.puhelinnumero && request.body.sarjanumero && request.body.pinkoodi && 
                request.body.ptilisaldo && request.body.ltilisaldo && request.body.luottoraja){
                const newData ={
                    etunimi: request.body.etunimi,
                    sukunimi: request.body.sukunimi,
                    osoite: request.body.osoite,
                    puhelinnumero: request.body.puhelinnumero,
                    sarjanumero: request.body.sarjanumero,
                    pinkoodi: request.body.pinkoodi,
                    ptilisaldo: request.body.ptilisaldo,
                    ltilisaldo: request.body.ltilisaldo,
                    luottoraja: request.body.luottoraja
                };
                asiakas.addFullClient(newData, function(err, result){
                    if(err){
                        response.json(err);
                    }
                    else{
                        response.json(result.affectedRows);
                        console.log("New data added successfully");
                    }
                    }
                );   
            }   
            else{
                response.json("data missing");
                console.log("data missing");
            }
    
        });

router.post('/addPankkiClient', function(request, response) {
    const {
        etunimi,
        sukunimi,
        osoite,
        puhelinnumero,
        sarjanumero,
        pinkoodi,
        ptilisaldo
    } = request.body;

    if (etunimi && sukunimi && osoite && puhelinnumero && sarjanumero && pinkoodi && ptilisaldo) {
        const newData = {
            etunimi,
            sukunimi,
            osoite,
            puhelinnumero,
            sarjanumero,
            pinkoodi,
            ptilisaldo,
        };
        asiakas.addPankkiClient(newData, function(err, result) {
            if (err) {
                response.json(err);
            } else {
                response.json(result.affectedRows);
                console.log("New data added successfully");
            }
        });
    } else {
        response.json("data missing");
        console.log("data missing");
    }
});

router.post('/addLuottoClient', function(request, response) {
    const {
        etunimi,
        sukunimi,
        osoite,
        puhelinnumero,
        sarjanumero,
        pinkoodi,
        ltilisaldo,
        luottoraja
    } = request.body;

    if (etunimi && sukunimi && osoite && puhelinnumero && sarjanumero && pinkoodi && ltilisaldo && luottoraja) {
        const newData = {
            etunimi,
            sukunimi,
            osoite,
            puhelinnumero,
            sarjanumero,
            pinkoodi,
            ltilisaldo,
            luottoraja
        };
        asiakas.addLuottoClient(newData, function(err, result) {
            if (err) {
                response.json(err);
            } else {
                response.json(result.affectedRows);
                console.log("New data added successfully");
            }
        });
    } else {
        response.json("data missing");
        console.log("data missing");
    }
});

module.exports=router;