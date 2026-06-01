from flask import Flask, render_template, request, redirect, session
import subprocess

app = Flask(__name__)
app.secret_key = "smartdictionarysecret"

# IMPORTANT: your exe path
DICTIONARY_EXE = r"D:\Smart Dictionary Project DSA\dictionary.exe"


# =========================
# LOGIN
# =========================
@app.route('/login', methods=['GET', 'POST'])
def login():

    if request.method == 'POST':

        username = request.form['username']
        password = request.form['password']

        try:
            with open('users.txt', 'r') as f:
                users = f.readlines()

            for u in users:
                u = u.strip()
                if not u:
                    continue

                stored_user, stored_pass = u.split(':')

                if username == stored_user and password == stored_pass:
                    session['user'] = username
                    return redirect('/')

        except:
            pass

        return render_template('login.html', error="Invalid credentials")

    return render_template('login.html')


# =========================
# SIGNUP
# =========================
@app.route('/signup', methods=['GET', 'POST'])
def signup():

    if request.method == 'POST':

        username = request.form['username']
        password = request.form['password']

        with open('users.txt', 'a') as f:
            f.write(f"{username}:{password}\n")

        return redirect('/login')

    return render_template('signup.html')


# =========================
# LOGOUT
# =========================
@app.route('/logout')
def logout():
    session.pop('user', None)
    return redirect('/login')


# =========================
# DASHBOARD
# =========================
@app.route('/')
def home():

    if 'user' not in session:
        return redirect('/login')

    result = subprocess.run(
        [DICTIONARY_EXE, "count"],
        capture_output=True,
        text=True
    )

    total = result.stdout.strip()

    return render_template(
        'index.html',
        username=session['user'],
        total=total
    )


# =========================
# SEARCH PAGE
# =========================
@app.route('/search-page')
def search_page():

    if 'user' not in session:
        return redirect('/login')

    return render_template('search.html', username=session['user'])


@app.route('/search', methods=['POST'])
def search():

    word = request.form['word']

    result = subprocess.run(
        [DICTIONARY_EXE, "search", word],
        capture_output=True,
        text=True
    )

    return render_template(
        'search.html',
        username=session['user'],
        result=result.stdout.strip()
    )


# =========================
# ADD PAGE
# =========================
@app.route('/add-page')
def add_page():

    if 'user' not in session:
        return redirect('/login')

    return render_template('add.html', username=session['user'])


@app.route('/add', methods=['POST'])
def add_word():

    word = request.form['word']
    meaning = request.form['meaning']

    result = subprocess.run(
        [DICTIONARY_EXE, "add", word, meaning],
        capture_output=True,
        text=True
    )

    return render_template(
        'add.html',
        username=session['user'],
        result=result.stdout.strip()
    )


# =========================
# DELETE PAGE
# =========================
@app.route('/delete-page')
def delete_page():

    if 'user' not in session:
        return redirect('/login')

    return render_template('delete.html', username=session['user'])


@app.route('/delete', methods=['POST'])
def delete_word():

    word = request.form['word']

    result = subprocess.run(
        [DICTIONARY_EXE, "delete", word],
        capture_output=True,
        text=True
    )

    return render_template(
        'delete.html',
        username=session['user'],
        result=result.stdout.strip()
    )


# =========================
# SUGGEST PAGE
# =========================
@app.route('/suggest-page')
def suggest_page():

    if 'user' not in session:
        return redirect('/login')

    return render_template('suggest.html', username=session['user'])


@app.route('/suggest', methods=['POST'])
def suggest():

    word = request.form['word']

    result = subprocess.run(
        [DICTIONARY_EXE, "suggest", word],
        capture_output=True,
        text=True
    )

    return render_template(
        'suggest.html',
        username=session['user'],
        suggestions=result.stdout.strip().split('\n')
    )


# =========================
# HISTORY
# =========================
@app.route('/history')
def history():

    if 'user' not in session:
        return redirect('/login')

    try:
        with open("history.txt", "r") as f:
            data = f.readlines()
    except:
        data = []

    return render_template(
        'history.html',
        username=session['user'],
        history=data
    )


# =========================
# ALL WORDS (FIXED)
# =========================
@app.route('/all-words')
def all_words():

    if 'user' not in session:
        return redirect('/login')

    result = subprocess.run(
        [DICTIONARY_EXE, "all"],
        capture_output=True,
        text=True
    )

    output = result.stdout.strip()

    words = output.split('\n') if output else []

    return render_template(
        'all_words.html',
        username=session['user'],
        words=words
    )


# =========================
# RUN APP
# =========================
if __name__ == '__main__':
    app.run(debug=True)