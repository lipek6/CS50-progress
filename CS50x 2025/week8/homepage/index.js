//These lines of code control the timing of the animations of the index.html(the homepage)
document.addEventListener('DOMContentLoaded', function(){
    let mypic = document.querySelector('#mypic');
    let introtext = document.querySelectorAll('.introtext');
    mypic.addEventListener('animationend', function() {
        for(let i = 0; i < introtext.length; i++){
            setTimeout(function(){introtext[i].classList.add("modded_typewriter");}, (i*1000));
            setTimeout(function(){introtext[i].style.visibility = "visible";}, (i*1000));
    }})

    introtext[2].addEventListener('animationend', function(){
        let line1 = document.querySelector('#initial_disclaimer_l1');
        setTimeout(function(){line1.classList.add("typewriter");}, 10);
        setTimeout(function(){line1.style.visibility = "visible";}, 10);

        let line2 = document.querySelector('#initial_disclaimer_l2');
        line1.addEventListener('animationend', function(){
            line2.classList.add("typewriter");
            line2.style.visibility = "visible";
            })

        line2.addEventListener('animationend', function(){
            let contacts = document.querySelectorAll('.contactpics');
            for(let i = 0; i < contacts.length; i++){
                contacts[i].classList.add("w3-animate-opacity");
                contacts[i].style.visibility = "visible";
            }})
        })
        let phonepic = document.querySelector('#phonepic');
        phonepic.addEventListener('click', function(){
            phonenumber.style.visibility = "visible";
            setTimeout(function(){phonenumber.style.visibility = "hidden";}, 5000);
        })
        let emailpic = document.querySelector('#emailpic');
        emailpic.addEventListener('click', function(){
            email.style.visibility = "visible";
            setTimeout(function(){email.style.visibility = "hidden";}, 5000);})
})
