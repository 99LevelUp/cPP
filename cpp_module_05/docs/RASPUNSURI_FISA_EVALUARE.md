# Ghid Complet pentru Fișa de Evaluare (Defense) — CPP Module 05

Acest ghid acoperă **fiecare secțiune din fișa de evaluare** și include întrebările frecvente ale peer-evaluatorilor, comenzile de verificare și posibilele modificări rapide cerute în timpul evaluării.

---

## 1. Preliminary Tests & Prerequisites

| Cerință din Fișa de Evaluare | Cum este îndeplinită în proiect | Cum demonstrezi evaluatorului |
| :--- | :--- | :--- |
| Compilare cu `c++` și `-Wall -Wextra -Werror` | Toate cele 4 `Makefile`-uri folosesc `CXX = c++` și `CXXFLAGS = -Wall -Wextra -Werror -std=c++98`. | Rulezi `make re` în fiecare director (`ex00`–`ex03`). |
| Standard `C++98` (fără C++11+) | Nu există `nullptr`, `auto`, `override`, `noexcept`, range-based `for`, `std::to_string`, etc. | Flag-ul `-std=c++98` este activ în `Makefile`. |
| Nicio funcție implementată în `.hpp` | Toate funcțiile (inclusiv `what()` din clasele de excepții) sunt doar declarate în `.hpp` și definite în `.cpp`. | Deschizi orice `.hpp` și arăți că există doar prototipuri. |
| Fără funcții C interzise (`*alloc`, `*printf`, `free`) | Folosim exclusiv `std::cout`, `std::ofstream`, `new` și `delete`. | `grep -rnE "printf|malloc|calloc|realloc|free\(" ex0*` |
| Fără `using namespace` și fără `friend` | Toate simbolurile standard sunt prefixate cu `std::`. `operator<<` folosește gettere publice, nu `friend`. | `grep -rnE "using namespace|friend" ex0*` |
| Fără librării externe sau STL containers/algorithms | Folosim doar `<iostream>`, `<string>`, `<exception>`, `<fstream>`, `<cstdlib>`, `<ctime>`. | Verificare rapidă a `#include`-urilor din toate fișierele. |
| Fără memory leaks | Toți pointerii alocați cu `new` în `ex02` și `ex03` sunt eliberați cu `delete`, iar `~AForm()` este `virtual`. | `valgrind --leak-check=full --show-leak-kinds=all ./intern` |

---

## 2. Ex00: Mommy, when I grow up, I want to be a bureaucrat!

### Checklist fișă de evaluare:
- [x] `Makefile` cu flag-urile corecte (`ex00/Makefile`).
- [x] Clasa `Bureaucrat` în **Orthodox Canonical Form** (4 metode canonice implementate).
- [x] Atribut `_name` constant (`const std::string _name`).
- [x] Atribut `_grade` între `1` (cel mai înalt) și `150` (cel mai mic).
- [x] Aruncă `GradeTooHighException` / `GradeTooLowException` la instanțiere invalidă.
- [x] Gettere: `getName()` și `getGrade()`.
- [x] Metode `incrementGrade()` (ex. `3 -> 2`) și `decrementGrade()` (ex. `2 -> 3`), care aruncă excepții la ieșirea din interval.
- [x] Excepțiile moștenesc `std::exception` și pot fi prinse cu `catch (std::exception& e)`.
- [x] Overload `operator<<` în formatul `<name>, bureaucrat grade <grade>.`.
- [x] `main.cpp` testează construcție validă, OCF, grade `0`, grade `151`, increment la `1`, decrement la `150`.

### Întrebări tipice la evaluare (Ex00) & Răspunsuri:
1. **De ce nu copiezi `_name` în `Bureaucrat::operator=`?**
   > Deoarece `_name` este declarat `const std::string`. În C++, un membru `const` nu poate fi modificat după ce obiectul a fost construit; singurul atribut mutabil care poate fi atribuit este `_grade`.
2. **De ce scazi `_grade` în `incrementGrade()`?**
   > Conform enunțului, gradul `1` este cel mai înalt rang, iar `150` cel mai scăzut. A promova un birocrat de la gradul `3` înseamnă a-l aduce la gradul `2` (`_grade--`).
3. **Ce reprezintă `const throw()` din `virtual const char* what() const throw();`?**
   > Primul `const` spune că pointerul returnat pointează către caractere constante; al doilea `const` spune că metoda nu modifică obiectul; `throw()` este specificația de excepții din C++98 care garantează că `what()` nu aruncă nicio excepție (obligatorie ca să potrivească semnătura din `std::exception`).
4. **Trebuie clasele de excepții să fie în Forma Canonică Ortodoxă?**
   > Nu — enunțul specifică explicit în Ex00 că clasele de excepții nu trebuie să fie în OCF, dar toate celelalte clase da.

---

## 3. Ex01: Form up, maggots!

### Checklist fișă de evaluare:
- [x] `Makefile` cu flag-urile corecte (`ex01/Makefile`).
- [x] Clasa `Form` în **Orthodox Canonical Form**.
- [x] Atribute: `_name` (`const`), `_isSigned` (`bool`, inițial `false`), `_gradeToSign` (`const`), `_gradeToExecute` (`const`).
- [x] **Toate atributele sunt `private`, nu `protected`.**
- [x] Validarea gradelor cu excepțiile `Form::GradeTooHighException` și `Form::GradeTooLowException`.
- [x] Gettere pentru toate atributele + overload `operator<<` care afișează starea completă a formularului.
- [x] `Form::beSigned(const Bureaucrat&)` schimbă `_isSigned` în `true` dacă `bureaucrat.getGrade() <= _gradeToSign`, altfel aruncă `Form::GradeTooLowException`.
- [x] `Bureaucrat::signForm(Form&)` apelează `beSigned()` și afișează mesajul de succes sau motivul eșecului.
- [x] `main.cpp` testează grade invalide, semnare eșuată, semnare reușită, caz limită (grad exact egal) și OCF.

### Întrebări tipice la evaluare (Ex01) & Răspunsuri:
1. **De ce ai folosit `class Form;` în `Bureaucrat.hpp` și `class Bureaucrat;` în `Form.hpp`?**
   > Pentru a evita o dependență circulară de `#include`. În headere folosim doar referințe (`Form&`, `const Bureaucrat&`), deci compilatorul are nevoie doar de forward declaration. Headerul complet este inclus în fișierele `.cpp`.
2. **Dacă gradul birocratului este exact egal cu `_gradeToSign`, poate semna?**
   > Da! Enunțul cere „greater than or equal to the required one”. În logica inversă a gradelor, asta înseamnă `bureaucrat.getGrade() <= _gradeToSign` (aruncăm excepție doar când `>`).

---

## 4. Ex02: No, you need form 28B, not 28C...

### Checklist fișă de evaluare:
- [x] `Makefile` cu flag-urile corecte (`ex02/Makefile`).
- [x] Clasa de bază redenumită `AForm`, abstractă (nu poate fi instanțiată), cu atributele rămase `private` în `AForm`.
- [x] 3 clase concrete în OCF, cu exact gradele, numele și acțiunile din enunț:
  - `ShrubberyCreationForm` (sign `145`, exec `137`) — creează `<target>_shrubbery` cu arbori ASCII.
  - `RobotomyRequestForm` (sign `72`, exec `45`) — zgomote de foraj + 50% succes / 50% eșec.
  - `PresidentialPardonForm` (sign `25`, exec `5`) — iertat de Zaphod Beeblebrox.
- [x] Constructorul parametrizat al fiecărei clase concrete primește **un singur parametru**: `target`.
- [x] `AForm::execute(Bureaucrat const & executor) const` verifică dacă formularul e semnat și dacă gradul executorului e suficient, apoi apelează metoda pur virtuală `executeAction()`.
- [x] `Bureaucrat::executeForm(AForm const & form) const` execută formularul și afișează succesul sau mesajul explicit de eroare.
- [x] `main.cpp` testează executare nesemnat, grade insuficiente, executare reușită pentru toate 3 formele, apeluri multiple la Robotomy și polimorfism prin pointer `AForm*`.

### Întrebări tipice la evaluare (Ex02) & Răspunsuri:
1. **De ce ai ales să faci verificările în `AForm::execute()` și nu în fiecare subclasă?**
   > Este design pattern-ul **Template Method** (sugerat și de enunț ca fiind varianta mai elegantă). Elimină duplicarea codului și garantează că nicio subclasă nu poate „uita” să verifice semnătura sau gradul înainte de execuție.
2. **De ce este `~AForm()` declarat `virtual`?**
   > Pentru distrugerea polimorfică corectă. Când ștergem un formular concret printr-un pointer `AForm*`, destructorul virtual asigură apelarea întâi a destructorului clasei derivate (eliberând `std::string _target`), apoi a destructorului `~AForm()`.
3. **De ce ai folosit `filename.c_str()` la `std::ofstream`?**
   > În standardul C++98, `std::ofstream` nu are constructor care primește `std::string`, ci doar `const char*`.

---

## 5. Ex03: At least this beats coffee-making

### Checklist fișă de evaluare:
- [x] `Makefile` cu flag-urile corecte (`ex03/Makefile`).
- [x] Clasa `Intern` în **Orthodox Canonical Form**.
- [x] Metoda `makeForm(formName, target)` returnează `AForm*` alocat dinamic și afișează `Intern creates <form>`, iar pentru un nume invalid afișează un mesaj clar de eroare și returnează `NULL`.
- [x] **Good dispatching:** Folosește un array de nume (`formNames[3]`) și un array de **pointeri la funcții membre** (`FormCreator creators[3]`) parcurse cu un singur `for`, **fără** structuri `if / else if / else`.
- [x] Zero memory leaks (toate formularele returnate de `makeForm()` sunt șterse cu `delete` în `main.cpp`).

### Întrebări tipice la evaluare (Ex03) & Răspunsuri:
1. **Explică linia `typedef AForm* (Intern::*FormCreator)(const std::string&) const;` și apelul `(this->*creators[i])(target)`.**
   > `FormCreator` este un tip de pointer la o funcție membră `const` a clasei `Intern` care primește `const std::string&` și returnează `AForm*`. La apel, `this->*creators[i]` dereferențiază pointerul în contextul instanței curente `this`, iar parantezele sunt necesare pentru precedența operatorilor înainte de `(target)`.
2. **Ce se întâmplă cu memoria dacă `makeForm` e apelat de 100 de ori?**
   > `makeForm` alocă pe heap (`new`) și transferă responsabilitatea (ownership) apelantului, care trebuie să apeleze `delete` pe pointerul returnat (dacă este nenul). Dacă numele formularului este invalid, nu se alocă nimic și se returnează `NULL`.

---

## 6. Posibile modificări live la evaluare (Chapter VIII)

Evaluatorul îți poate cere o modificare rapidă (2–5 minute). Iată cele mai probabile scenarii și cum le rezolvi instant:

- **„Fă `Intern::makeForm` să arunce o excepție în loc să returneze `NULL` pentru un formular inexistent.”**
  - Adaugi în `Intern.hpp` o clasă `class UnknownFormException : public std::exception { public: virtual const char* what() const throw(); };`, definești `what()` în `Intern.cpp` și înlocuiești `return NULL;` cu `throw Intern::UnknownFormException();`. Apoi în `main.cpp` prinzi apelul într-un `try / catch`.
- **„Adaugă un al 4-lea tip de formular în `Intern`.”**
  - Creezi metoda `createNewForm` în `Intern`, mărești dimensiunea array-urilor `formNames[4]` și `creators[4]` și schimbi limita din `for` la `4`. (Fără niciun `else if`!)
- **„Afișează un mesaj diferit sau verifică în `beSigned()` dacă formularul este deja semnat.”**
  - În `AForm::beSigned`, înainte de `this->_isSigned = true;`, poți verifica `if (this->_isSigned)` și fie afișezi un avertisment, fie arunci o excepție dedicată `FormAlreadySignedException`.

---

## 7. Comenzi rapide de verificare înainte de predare

```bash
# 1. Compilare completă în toate exercițiile
for d in ex00 ex01 ex02 ex03; do (cd "$d" && make re); done

# 2. Verificare absență relink (al doilea make nu trebuie să recompileze)
for d in ex00 ex01 ex02 ex03; do (cd "$d" && make); done

# 3. Verificare memory leaks cu Valgrind (pe Linux)
valgrind --leak-check=full --show-leak-kinds=all ./ex02/forms
valgrind --leak-check=full --show-leak-kinds=all ./ex03/intern

# 4. Curățare completă înainte de git add/commit/push
for d in ex00 ex01 ex02 ex03; do (cd "$d" && make fclean && rm -f *_shrubbery); done
```
