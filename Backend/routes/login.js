const express = require('express');
const router = express.Router();
const bcrypt = require('bcryptjs');
const login = require('../models/login_model');

router.post('/', 
  function(request, response) {
    console.log(request.body.pinkoodi);
    console.log(request.body.sarjanumero);
    if(request.body.pinkoodi && request.body.sarjanumero){
      const sarjanumero = request.body.sarjanumero;
      const pin = request.body.pinkoodi;
        login.checkPin(sarjanumero, function(dbError, dbResult) {
          if(dbError){
            response.json(dbError);
          }
          else{
            if (dbResult.length > 0) {
              bcrypt.compare(pin,dbResult[0].pinkoodi, function(err,compareResult) {
                if(compareResult) {
                  console.log("success");
                  response.send(true);
                }

                else {
                    console.log("wrong pin");
                    response.send(false);
                }			
              }
              );
            }
            else{
              console.log("no pincode found with that serial number");
              response.send(false);
            }
          }
          }
        );
      }
    else{
      console.log("data missing");
      response.send(false);
    }
  }
);

module.exports=router;