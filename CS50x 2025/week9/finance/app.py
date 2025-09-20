# So, I just writed this text without thinking much because I was happy, and probably there is a lot of gramatical errors and things that maybe won't
# make sense. So, to make a long story short, Thanks you all, this course was one of the best things that happened in my entire life.



#  Well, it is finally done, but I don't know exactly why this code looks so.... ugly? or at least it does look like it could be way better.
# Anyway, I think I will get better eventually. I just need to say a really big thank you to the CS50 team, to David Malan, Yullia, Brian,
# Doug and everyone. You guys made me get into programming in a way that now I love it and that is the thing I want to do for the rest of my life.
# I am a brazilian and I took this course during the 3 months that I was waiting for my CS University lectures begin because I wanted
# to get in there knowing something and this course gave me much more than just something. Now my university (to be specific, I am
# studying at the Federal University of Pernambuco, which is on the top 5 best computer scinece universites in the country and it has a really
# big test score (at least this year it was the bigger of my region) on the ENEM, a national exam that lets you get into an public university
# which are the best options here in Brazil) began and it is being really nice getting in there having a solid foundation,
# and that is thanks for you guys.
import os
import datetime

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    id = session["user_id"]
    concatinated_symbols = db.execute(
        "SELECT DISTINCT(symbol), SUM(shares) AS shares FROM obtained WHERE id_foreign=? GROUP BY symbol", id)

    actual_prices = []
    for row in concatinated_symbols:
        holder = lookup(row["symbol"])
        actual_prices.append(holder["price"])
    cash = db.execute("SELECT cash FROM users WHERE id=?", id)

    i = 0
    total = 0
    for price in actual_prices:
        total += price * concatinated_symbols[i]["shares"]
        i += 1

    if not concatinated_symbols:
        return render_template("index.html", stocks="", prices="", cash="", total="")
    return render_template("index.html", stocks=concatinated_symbols, prices=actual_prices, cash=cash[0]["cash"], total=total)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        if lookup(symbol) == None:
            return apology("INVALID SYMBOL", 400)

        shares = request.form.get("shares")
        if not shares:
            return apology("MISSING SHARES", 400)

        try:
            if not float(shares).is_integer():
                return apology("PROVIDE AN INTEGER PLEASE", 400)
        except ValueError:
            return apology("PROVIDE AN INTEGER PLEASE", 400)

        if int(shares) < 1:
            return apology("INVALID AMOUNT OF SHARES", 400)

        id = session["user_id"]
        old_amount = db.execute("SELECT cash FROM users WHERE id=?", id)
        if old_amount:
            symbol_data = lookup(symbol)
            transaction_price = int(shares) * float(symbol_data["price"])
            new_amount = old_amount[0]["cash"] - transaction_price
            if new_amount < 0:
                return apology("CAN'T AFFORD", 400)
            db.execute("UPDATE users SET cash = (?) WHERE id=?", new_amount, id)
            db.execute("INSERT INTO history(id_foreign_transaction, symbol, shares, price, time) VALUES(?, ?, ?, ?, ?)",
                       id, symbol_data["symbol"], int(shares), symbol_data["price"], datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"))
            already = db.execute(
                "SELECT DISTINCT symbol, SUM(shares) AS shares FROM obtained WHERE id_foreign=? GROUP BY symbol", id)

            if already == []:
                db.execute("INSERT INTO obtained(id_foreign, symbol, shares) VALUES(?, ?, ?)",
                           id, symbol_data["symbol"], int(shares))
            elif not symbol == already[0]["symbol"]:
                db.execute("INSERT INTO obtained(id_foreign, symbol, shares) VALUES(?, ?, ?)",
                           id, symbol_data["symbol"], int(shares))
            else:
                db.execute("UPDATE obtained SET shares=? WHERE id_foreign=? AND symbol=?",
                           int(shares) + int(already[0]["shares"]), id, symbol_data["symbol"])
            return redirect("/")

        else:
            return apology("ERROR", 400)
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    id = session["user_id"]
    transaction_info = db.execute(
        "SELECT symbol, price, shares, cash, time FROM history JOIN users ON history.id_foreign_transaction=users.id WHERE id=?", id)
    if not transaction_info:
        return render_template("history.html", transaction_info=[{"symbol": ""}, {"shares": ""}, {"price": ""}, {"time": ""}])
    else:
        return render_template("history.html", transaction_info=transaction_info)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute("SELECT * FROM users WHERE username = ?", request.form.get("username"))

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicing a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        # Case of invalid symbol
        if lookup(symbol) == None:
            return apology("INVALID SYMBOL", 400)
        # lookup will return a dict (important to remember)
        return render_template("quoted.html", symbol_data=lookup(symbol))
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":

        username = request.form.get("username")
        password = request.form.get("password")
        confirmation = request.form.get("confirmation")

        if not username:
            return apology("WHERE IS THE USERNAME?!", 400)
        elif not password:
            return apology("WHERE IS THE PASSWORD?!", 400)
        elif password != confirmation:
            return apology("PASSWORDS DON'T MATCH!", 400)

        elif db.execute("SELECT username FROM users WHERE username=?", username):
            return apology("USERNAME NOT AVAILABLE", 400)

        try:
            db.execute("INSERT INTO users(username, hash) VALUES(?, ?)",
                       username, generate_password_hash(password))
            holder = db.execute("SELECT id FROM users WHERE username=?", username)
            session["user_id"] = holder[0]["id"]
            return redirect("/")
        except ValueError:
            return apology("USERNAME NOT AVAILABLE", 400)

    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    id = session["user_id"]
    if request.method == "POST":
        shares = request.form.get("shares")
        if not shares:
            return apology("MISSING SHARES", 400)
        if int(shares) < 1:
            return apology("PLEASE, PROVIDE A POSITIVE INTEGER", 400)
        try:
            if not float(shares).is_integer():
                return apology("PLEASE, PROVIDE AN INTEGER", 400)
        except ValueError:
            return apology("PLEASE, PROVIDE AN INTEGER", 400)
        option = request.form.get("symbol")
        if not option:
            return apology("SELECT AN OPTION", 400)
        exists = db.execute(
            "SELECT DISTINCT(symbol), SUM(shares) AS shares FROM obtained WHERE id_foreign=? AND symbol=? GROUP BY symbol", id, option)

        if int(exists[0]["shares"]) < int(shares):
            return apology("YOU DON'T HAVE ENOUGH STOCKS", 400)

        price = lookup(option)["price"]
        db.execute("INSERT INTO history(id_foreign_transaction, symbol, shares, price, time) VALUES(?, ?, -?, ?, ?)",
                   id, option, shares, price, datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"))
        db.execute("UPDATE users SET cash=cash+? WHERE id=?",
                   int(shares)*int(lookup(option)["price"]), id)
        db.execute("UPDATE obtained SET shares=shares-? WHERE id_foreign=? AND symbol=?",
                   int(shares), id, option)
        exists = db.execute(
            "SELECT DISTINCT(symbol), SUM(shares) AS shares FROM obtained WHERE id_foreign=? AND symbol=? GROUP BY symbol", id, option)

        if int(exists[0]["shares"]) <= 0:
            db.execute("DELETE FROM obtained WHERE symbol=? AND id_foreign=?", option, id)
        return redirect("/")
    else:
        your_stocks = db.execute("SELECT DISTINCT symbol FROM obtained WHERE id_foreign=?", id)
        return render_template("sell.html", your_stocks=your_stocks)


@app.route("/change", methods=["GET", "POST"])
@login_required
def change():
    if request.method == "POST":
        id = session["user_id"]
        old_hash = db.execute("SELECT hash FROM users WHERE id=?", id)
        given_old = request.form.get("old_password")
        if check_password_hash(old_hash[0]["hash"], given_old) == False:
            return apology("OLD PASSWORD IS WRONG", 403)
        elif not request.form.get("new_password"):
            return apology("must provide new password", 403)
        elif not request.form.get("new_password") == request.form.get("confirm_new_password"):
            return apology("password and confirmation does not match each other", 403)
        db.execute("UPDATE users SET hash=? WHERE id=?",
                   generate_password_hash(request.form.get("new_password")), id)
        return redirect("/logout")
    else:
        return render_template("change.html")
