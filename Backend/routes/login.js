const express = require('express');
const router = express.Router();
const bcrypt = require('bcryptjs');
const login = require('../models/login_model');
const jwt = require('jsonwebtoken');
const dotenv = require('dotenv');
dotenv.config({ path: './environment.env' });

if(!process.env.MY_TOKEN) {
  console.log("MY_TOKEN not set in .env file");
  process.exit(1);
}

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
                  login.getName(sarjanumero, function(dbError, dbResult) {
                    if(dbError){
                      response.json(dbError);
                      console.log("Error getting name from database");
                    }
                    else{
                      if(dbResult.length == 0){
                        console.log("Error getting name from database");
                        response.send(false);
                      }
                      else{
                      console.log("name: " + dbResult[0].etunimi + " " + dbResult[0].sukunimi);
                      const token = generateAccessToken({ sarjanumero: sarjanumero });
                      response.setHeader('Content-Type', 'application/json'); 
                      response.json({
                        etunimi: dbResult[0].etunimi,
                        sukunimi: dbResult[0].sukunimi,
                        idasiakas: dbResult[0].idasiakas,
                        sarjanumero: sarjanumero,
                        token: token});
                      }}
                  })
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
function generateAccessToken(payload) {
  return jwt.sign(payload, process.env.MY_TOKEN, { expiresIn: '1800s' });
}

module.exports=router;