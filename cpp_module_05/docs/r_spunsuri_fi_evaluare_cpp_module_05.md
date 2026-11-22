# Răspunsuri și Ghid de Pregătire pentru Fișa de Evaluare (CPP Module 05)

Acest document acoperă **punct cu punct** toate cerințele din fișa oficială de evaluare (`ng_4_cpp_module_05.pdf`), cu dovezi din cod și răspunsuri clare, pe înțelesul tău, pentru întrebările pe care ți le poate pune evaluatorul.

---

## 1. Preliminary Tests & Prerequisites (Verificări preliminare)

### Ce verifică evaluatorul
* Codul compilează cu `c++` și flag-urile `-Wall -Wextra -Werror` și respectă standardul `C++98`.
* Nu există nicio funcție implementată într-un fișier header (`.hpp`).
* Nu există funcții interzise: `*alloc`, `*printf`, `free`, `using namespace`, `friend`, biblioteci externe, STL (`vector`, `map`, `<algorithm>`) sau funcții C++11+.
* Nu există memory leaks (verificat cu `valgrind` pe Linux sau `leaks` pe macOS).

### Cum dovedești rapid în terminal
```bash
# 1. Verifică compilarea curată și lipsa relink-ului (al doilea 'make' spune "Nothing to be done")
for d in ex00 ex01 ex02 ex03; do (cd "$d" && make re && make); done

# 2. Verifică lipsa cuvintelor și funcțiilor interzise
grep -rnE "using namespace|friend|printf|malloc|calloc|realloc|free\(" ex00 ex01 ex02 ex03

# 3. Verifică memory leaks (ex02 și ex03 alocă memorie pe heap)
valgrind --leak-check=full --show-leak-kinds=all ./ex02/forms
valgrind --leak-check=full --show-leak-kinds=all ./ex03/intern
```

### Întrebări rapide
* **„De ce avem `-std=c++98` în Makefile?”**
  > Ca să garantăm că nu am folosit din greșeală funcții apărute în C++11 sau mai noi (cum ar fi `nullptr`, `auto`, `override` sau `std::to_string`).
* **„De ce nu ai scris nici măcar un getter scurt într-o singură linie în `.hpp`?”**
  > Pentru că regula modulului spune că orice implementare de funcție pusă într-un header (cu excepția template-urilor) duce automat la nota `0` pe acel exercițiu.

---

## 2. Ex00: Mommy, when I grow up, I want to be a bureaucrat!

### Checklist din fișa de evaluare
* [x] Există `Makefile` cu flag-urile corecte și `main.cpp` cu teste suficiente.
* [x] `Bureaucrat` este în **Orthodox Canonical Form** (constructor default, copy constructor, `operator=`, destructor).
* [x] Are nume constant (`const std::string _name`) și grad între `1` (cel mai mare) și `150` (cel mai mic).
* [x] Aruncă excepții la creare cu grad prea mare (`< 1`) sau prea mic (`> 150`).
* [x] Are gettere (`getName()`, `getGrade()`) și funcții de incrementare/decrementare (`incrementGrade()` schimbă `3` în `2`, `decrementGrade()` schimbă `2` în `3`).
* [x] Excepțiile moștenesc `std::exception` (pot fi prinse cu `catch (std::exception& e)`).
* [x] Există supraincarcarea lui `operator<<` în formatul `<name>, bureaucrat grade <grade>.`.

### Întrebări probabile & răspunsuri pregătite
1. **„De ce nu copiezi `_name` în `Bureaucrat::operator=`?”**
   > Pentru că `_name` este `const`. În C++, un membru constant primește valoare o singură dată, în lista de inițializare a constructorului, și nu poate fi suprascris ulterior. De aceea, `operator=` copiază doar `_grade`.
2. **„De ce `incrementGrade()` face `_grade--` și nu `_grade++`?”**
   > Pentru că în sistemul birocratic din enunț, `1` este cel mai înalt rang și `150` cel mai mic. Așadar, promovarea unui birocrat de la gradul `3` înseamnă trecerea la gradul `2`.
3. **„De ce ai scris `virtual const char* what() const throw();` la excepții?”**
   > Ca să suprascriem metoda `what()` din clasa de bază `std::exception`. Specificatorul `throw()` din C++98 garantează că metoda `what()` nu aruncă excepții la rândul ei; fără el, semnătura nu s-ar potrivi cu `std::exception::what()` și compilatorul ar da eroare.
4. **„De ce clasele de excepții nu sunt în Orthodox Canonical Form?”**
   > Enunțul precizează explicit în `ex00` că clasele de excepții nu trebuie proiectate în OCF.

---

## 3. Ex01: Form up, maggots!

### Checklist din fișa de evaluare
* [x] `Makefile` + `main.cpp` cu teste complete + OCF pentru `Bureaucrat` și `Form`.
* [x] Clasa `Form` are: nume (`const`), `bool` semnat (inițial `false`), grad necesar la semnare (`const`), grad necesar la execuție (`const`).
* [x] **Toate atributele lui `Form` sunt `private`, NU `protected`.**
* [x] Gradele lui `Form` respectă limitele `1..150` și aruncă `Form::GradeTooHighException` / `Form::GradeTooLowException`.
* [x] Există gettere pentru toate atributele și `operator<<` care afișează starea completă a formularului.
* [x] Există `Form::beSigned(const Bureaucrat&)` și `Bureaucrat::signForm(Form&)`.

### Întrebări probabile & răspunsuri pregătite
1. **„De ce ai pus `class Form;` în `Bureaucrat.hpp` în loc de `#include "Form.hpp"`?”**
   > Pentru a evita o dependență circulară de `#include` (deoarece și `Form.hpp` are nevoie de `Bureaucrat`). Cu *forward declaration*, fiecare header poate fi inclus și compilat independent.
2. **„Dacă un formular cere gradul `50`, poate un birocrat cu gradul `50` să îl semneze?”**
   > Da! Condiția de eșec din `beSigned()` este `if (bureaucrat.getGrade() > this->_gradeToSign)`. Pentru `50 > 50`, rezultatul este fals, deci birocratul reușește să semneze formularul.
3. **„Cum funcționează `signForm()` dacă `beSigned()` aruncă o excepție?”**
   > `signForm()` apelează `form.beSigned(*this)` într-un bloc `try`. Dacă nu apare nicio excepție, afișează `<bureaucrat> signed <form>`. Dacă apare o excepție, intră în `catch (std::exception& e)` și afișează `<bureaucrat> couldn't sign <form> because <e.what()>.`.

---

## 4. Ex02: No, you need form 28B, not 28C...

### Checklist din fișa de evaluare
* [x] `Makefile` + `main.cpp` cu teste pentru toate cele 3 formulare (succes, nesemnat, grad prea mic).
* [x] `AForm` este **clasă abstractă**, iar atributele ei rămân **`private`** în clasa de bază.
* [x] Cele 3 clase concrete respectă OCF, au gradele și acțiunile din enunț și primesc **un singur parametru** în constructor (`target`):
  * `ShrubberyCreationForm`: sign `145`, exec `137` → creează `<target>_shrubbery` cu arbori ASCII.
  * `RobotomyRequestForm`: sign `72`, exec `45` → zgomote de foraj + 50% succes / 50% eșec.
  * `PresidentialPardonForm`: sign `25`, exec `5` → `<target> has been pardoned by Zaphod Beeblebrox.`
* [x] Există `AForm::execute(Bureaucrat const & executor) const` care verifică semnătura și gradul, apoi execută acțiunea.
* [x] Există `Bureaucrat::executeForm(AForm const & form) const`.

### Întrebări probabile & răspunsuri pregătite
1. **„Ce face clasa `AForm` să fie abstractă?”**
   > Faptul că are o metodă pur virtuală: `virtual void executeAction() const = 0;`. Asta împiedică instanțierea directă a unui obiect `AForm` și obligă fiecare clasă derivată să își implementeze propria acțiune.
2. **„De ce ai ales să verifici semnătura și gradul în `AForm::execute()` și nu în fiecare clasă copil?”**
   > Este tiparul *Template Method*: evităm duplicarea acelorași verificări în 3 locuri diferite și garantăm că nicio clasă copil nu poate „uita” să verifice dacă formularul e semnat sau dacă birocratul are gradul necesar. Fișa de evaluare acceptă ambele variante, dar subiectul indică faptul că aceasta este varianta mai elegantă.
3. **„De ce destructorul lui `AForm` este `virtual`?”**
   > Ca să prevenim memory leaks atunci când ștergem un obiect derivat printr-un pointer de bază (`AForm*`). Destructorul virtual garantează că se apelează mai întâi destructorul clasei copil (eliberând `std::string _target`), și apoi cel al lui `AForm`.
4. **„De ce folosești `filename.c_str()` la `std::ofstream` în `ShrubberyCreationForm`?”**
   > În standardul C++98, constructorul lui `std::ofstream` acceptă doar `const char*`, nu `std::string`. Suportul direct pentru `std::string` a fost introdus abia în C++11.

---

## 5. Ex03: At least this beats coffee-making

### Checklist din fișa de evaluare
* [x] `Makefile` + `main.cpp` cu teste pentru formulare valide și un formular inexistent + `delete` pe toate formularele alocate.
* [x] Clasa `Intern` este în OCF și are metoda `makeForm(formName, target)`.
* [x] **Good dispatching:** `makeForm()` folosește un **array de pointeri la funcții membre**, FĂRĂ `if / else if / else`.

### Întrebări probabile & răspunsuri pregătite
1. **„Explică-mi cum funcționează linia `return (this->*creators[i])(target);`.”**
   > Avem două array-uri paralele: `formNames[3]` cu numele formularelor și `creators[3]` cu pointeri către 3 funcții membre private ale lui `Intern`. Când bucla `for` găsește potrivirea la indexul `i`, `creators[i]` ia pointerul la funcția potrivită, `this->*` o leagă de instanța curentă `Intern`, iar `(target)` o apelează cu parametrul primit. Parantezele din jurul `(this->*creators[i])` sunt necesare din cauza priorității operatorilor.
2. **„Cine șterge memoria alocată de `Intern::makeForm()`?”**
   > Apelantul (în cazul nostru `main.cpp`). Deoarece `makeForm()` folosește `new` și returnează un pointer `AForm*` (sau `NULL` dacă numele nu există), trebuie să verificăm `if (form != NULL)` și să facem `delete form;` când terminăm cu el, ca să nu avem memory leaks.
3. **„De ce nu ai pus `if / else if / else`? Nu era mai simplu?”**
   > Ar fi fost mai scurt, dar subiectul și fișa de evaluare interzic explicit lanțurile `if / else if / else`. Cu array-ul de pointeri la funcții membre, dacă mâine mai adăugăm 10 formulare noi, doar le punem în cele două liste fără să umplem codul de ramuri `if`.

---

## 6. Pregătire pentru modificarea rapidă din timpul evaluării (Chapter VIII)

Subiectul menționează că evaluatorul îți poate cere o mică modificare live (de câteva minute) pentru a verifica că înțelegi codul. Iată cele mai probabile 3 cerințe și pașii exacți:

### Scenariul 1: „Fă `Intern::makeForm` să arunce o excepție în loc să returneze `NULL`”
1. În `Intern.hpp`, în `public:`, adaugi:
   ```cpp
   class UnknownFormException : public std::exception
   {
       public:
           virtual const char* what() const throw();
   };
   ```
2. În `Intern.cpp`, adaugi implementarea lui `what()` și înlocuiești `return NULL;` din `makeForm()` cu `throw Intern::UnknownFormException();`.
3. În `main.cpp`, pui testul pentru formularul inexistent într-un bloc `try { ... } catch (std::exception& e) { std::cout << e.what() << std::endl; }`.

### Scenariul 2: „Afișează un mesaj special dacă încerci să semnezi un formular deja semnat”
1. În `Form::beSigned()` (sau `AForm::beSigned()`), verifici la început:
   ```cpp
   if (this->_isSigned)
       throw Form::AlreadySignedException(); // sau afișezi un mesaj, după cum cere evaluatorul
   ```
2. Declari `AlreadySignedException` în `.hpp` și implementezi `what()` în `.cpp`.

### Scenariul 3: „Adaugă un al 4-lea formular în `Intern`”
1. Creezi metoda privată `createNoulFormular` în `Intern.hpp` și `Intern.cpp`.
2. Mărești dimensiunea celor două array-uri `formNames[4]` și `creators[4]` din `Intern::makeForm()`, adaugi noul nume și `&Intern::createNoulFormular`, și schimbi bucla la `i < 4`.

---

## 7. Checklist final înainte de `git push`

* [ ] Ai șters toate fișierele obiect, executabilele și fișierele `*_shrubbery` (`make fclean`).
* [ ] Ai verificat că **NU** ai urcat folderul `docs/` în repository-ul de predare (doar `ex00/`, `ex01/`, `ex02/`, `ex03/`).
* [ ] Ai rulat `git status` și `git diff` ca să verifici că toate numele de fișiere respectă exact enunțul.