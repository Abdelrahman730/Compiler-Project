#include <iostream>
#include <regex>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <string>

std::vector<std::string> datatypes = { "integer", "float", "string", "boolean" };
std::vector<std::string> keywords = { "read", "write", "begin", "endwhile", "endif", "end", "declare", "real", "set", "if", "then", "else", "while", "do", "until", "enduntil", "call" };
std::vector<std::string> operators = { "+", "-", "*", "/", "=", ">", "<", "!" };
std::vector<std::string> parentheses = { "(", ")" };
std::string identifier = "[a-zA-Z][a-zA-Z0-9]*";
std::string number = "[0-9]+(\\.[0-9]+)?";
std::string comment = "\\{([a-zA-Z0-9]|\\s+)*\\}";
std::string semicolon = "\\;";

struct Token {
    std::string token_type;
    std::string value;

    Token(const std::string& type, const std::string& val) : token_type(type), value(val) {}
};

struct Node
{
    std::string token_name;
    std::vector<Node*> childrenNodes;
    Node* parent;
    Node(Node* parent, const std::string& name)
    {
        token_name = name;
    }
};

class ParseTree
{
public:
    void addNode(const std::string& parent_name, const std::string& name)
    {
        Node* parentReference = nullptr;
        for (int i = nodes.size() - 1; i >= 0; i--)
        {
            if (parent_name == nodes[i]->token_name)
            {
                parentReference = nodes[i];
                break;
            }
        }
        Node* newNode = new Node(parentReference, name);
        nodes.push_back(newNode);
        if (nodes.size() != 1)
            parentReference->childrenNodes.push_back(newNode);
        else
            head = newNode;
    }
    Node* getHead()
    {
        return this->head;
    }
private:
    std::vector<Node*> nodes;
    Node* head = nullptr;
};

class Parser {
private:
    std::vector<Token> tokens;
    std::vector<Token>::iterator current_token;
    ParseTree tree;

public:
    Parser(const std::vector<Token>& t) : tokens(t), current_token(tokens.begin()) {}

    void parse() {
        tree.addNode("", "program");
        program();
        if (current_token == tokens.end()) {
            std::cout << "Parsing Successful!" << std::endl;
        }
        else {
            throw std::runtime_error("Unexpected token: " + current_token->value);
        }
        std::cout << "program" << "\n";
        visualizeTree(tree.getHead());
    }

private:
    void program() {
        if (current_token != tokens.end() && current_token->value == "begin") {
            ++current_token;
            tree.addNode("program", "begin");
            tree.addNode("program", "statements_block");
            statements_block();
            if (current_token != tokens.end() && current_token->value == "end") {
                ++current_token;
                tree.addNode("program", "end");
            }
            else {
                throw std::runtime_error("Syntax error: Invalid program structure at " + current_token->value);
            }
        }
        else {
            throw std::runtime_error("Syntax error: Invalid program structure at " + current_token->value);
        }
    }

    void statements_block() {
        while (current_token != tokens.end() && (current_token->value != "end" && current_token->value != "endif" && current_token->value != "endwhile")) {
            tree.addNode("statements_block", "statement");
            statement();
        }
    }

    void statement() {
        if (current_token != tokens.end()) {
            if (current_token->value == "declare") {
                tree.addNode("statement", "declare_statement");
                declare_statement();
            }
            else if (current_token->value == "set") {
                tree.addNode("statement", "assign_statement");
                assign_statement();
            }
            else if (current_token->value == "read") {
                tree.addNode("statement", "read_statement");
                read_statement();
            }
            else if (current_token->value == "write") {
                tree.addNode("statement", "write_statement");
                write_statement();
            }
            else if (current_token->value == "if") {
                tree.addNode("statement", "if_statement");
                if_statement();
            }
            else if (current_token->value == "else") {
                tree.addNode("statement", "else_block");
                else_block();
            }
            else if (current_token->value == "while") {
                tree.addNode("statement", "while_loop");
                while_loop();
            }
            else {
                throw std::runtime_error("Syntax error: Invalid statement at " + current_token->value);
            }
        }
    }

    void declare_statement() {
        if (current_token != tokens.end() && current_token->value == "declare") {
            ++current_token;
            tree.addNode("declare_statement", "declare");
            tree.addNode("declare_statement", "datatype");
            tree.addNode("declare_statement", "identifier");
            datatype();
            identifier();
            if (current_token != tokens.end() && current_token->value == ";") {
                tree.addNode("declare_statement", "semi-colon");
                ++current_token;
            }
            else {
                throw std::runtime_error("Syntax error: Missing semicolon at " + current_token->value);
            }
        }
    }

    void datatype() {
        if (current_token != tokens.end() && std::find(datatypes.begin(), datatypes.end(), current_token->value) != datatypes.end()) {
            tree.addNode("datatype", current_token->value);
            ++current_token;
        }
        else {
            throw std::runtime_error("Syntax error: Invalid datatype at " + current_token->value);
        }
    }

    void identifier() {
        if (current_token != tokens.end() && current_token->token_type == "IDENTIFIER") {
            tree.addNode("identifier", current_token->value);
            ++current_token;
        }
        else {
            throw std::runtime_error("Syntax error: Invalid identifier at " + current_token->value);
        }
    }

    void assign_statement() {
        if (current_token != tokens.end() && current_token->value == "set") {
            tree.addNode("assign_statement", "set");
            ++current_token;
            tree.addNode("assign_statement", "identifier");
            identifier();
            if (current_token != tokens.end() && current_token->value == "=") {
                ++current_token;
                tree.addNode("assign_statement", "=");
                tree.addNode("assign_statement", "expression");
                expression();
                if (current_token != tokens.end() && current_token->value == ";") {
                    ++current_token;
                    tree.addNode("assign_statement", "semi-colon");
                }
                else {
                    throw std::runtime_error("Syntax error: Missing semicolon at " + current_token->value);
                }
            }
            else {
                throw std::runtime_error("Syntax error: Invalid assignment at " + current_token->value);
            }
        }
    }

    void expression() {
        if (current_token != tokens.end() && (current_token->token_type == "IDENTIFIER" || current_token->token_type == "NUMBER")) {
            if (current_token->token_type == "IDENTIFIER")
            {
                tree.addNode("expression", "identifier");
                tree.addNode("identifier", current_token->value);
            }
            else
            {
                tree.addNode("expression", "number");
                tree.addNode("number", current_token->value);
            }
            ++current_token;
            if (current_token != tokens.end() && std::find(operators.begin(), operators.end(), current_token->value) != operators.end()) {
                tree.addNode("expression", "operator");
                tree.addNode("operator", current_token->value);
                ++current_token;
                expression();
            }
        }
        else {
            throw std::runtime_error("Syntax error: Invalid expression at " + current_token->value);
        }
    }

    void read_statement() {
        if (current_token != tokens.end() && current_token->value == "read") {
            tree.addNode("read_statement", "read");
            tree.addNode("read_statement", "identifier");
            ++current_token;
            identifier();
            if (current_token != tokens.end() && current_token->value == ";") {
                ++current_token;
                tree.addNode("read_statement", ";");
            }
            else {
                throw std::runtime_error("Syntax error: Missing semicolon at " + current_token->value);
            }
        }
    }

    void write_statement() {
        if (current_token != tokens.end() && current_token->value == "write") {
            tree.addNode("write_statement", "write");
            tree.addNode("write_statement", "identifier");
            ++current_token;
            identifier();
            if (current_token != tokens.end() && current_token->value == ";") {
                tree.addNode("write_statement", "semi-colon");
                ++current_token;
            }
            else {
                throw std::runtime_error("Syntax error: Missing semicolon at " + current_token->value);
            }
        }
    }
    void else_block() {
        if (current_token != tokens.end() && current_token->value == "else") {
            tree.addNode("else_block", "statements_block");
            ++current_token;
            statements_block();
        }
    }
    void if_statement() {
        if (current_token != tokens.end() && current_token->value == "if") {
            tree.addNode("if_statement", "if");
            tree.addNode("if_statement", "condition");
            ++current_token;
            condition();
            if (current_token != tokens.end() && current_token->value == "then") {
                tree.addNode("if_statement", "then");
                tree.addNode("if_statement", "statements_block");
                ++current_token;
                statements_block();
                if (current_token != tokens.end() && current_token->value == "endif") {
                    tree.addNode("if_statement", "endif");
                    ++current_token;
                }
                else {
                    throw std::runtime_error("Syntax error: Missing endif at " + current_token->value);
                }
            }
            else {
                throw std::runtime_error("Syntax error: Invalid if statement at " + current_token->value);
            }
        }
    }

    void condition() {
        tree.addNode("condition", "expression");
        expression();
        /*if (current_token != tokens.end() && std::find(operators.begin(), operators.end(), current_token->value) != operators.end()) {
            tree.addNode("condition", "operator");
            tree.addNode("operator", current_token->value);
            tree.addNode("condition", "expression");
            ++current_token;
            expression();
        }
        else {
            throw std::runtime_error("Syntax error: Invalid condition at " + current_token->value);
        }*/
    }

    void while_loop() {
        if (current_token != tokens.end() && current_token->value == "while") {
            tree.addNode("while_loop", "while");
            tree.addNode("while_loop", "expressions");
            ++current_token;
            expressions();
            if (current_token != tokens.end() && current_token->value == "do") {
                tree.addNode("while_loop", "do");
                tree.addNode("while_loop", "statements_block");
                ++current_token;
                statements_block();
                if (current_token != tokens.end() && current_token->value == "endwhile") {
                    tree.addNode("while_loop", "endwhile");
                    ++current_token;
                }
                else {
                    throw std::runtime_error("Syntax error: Missing endwhile at " + current_token->value);
                }
            }
            else {
                throw std::runtime_error("Syntax error: Missing do at " + current_token->value);
            }
        }
    }

    void expressions() {
        while (current_token != tokens.end() && (current_token->token_type == "IDENTIFIER" || current_token->token_type == "NUMBER")) {
            if (current_token->token_type == "IDENTIFIER")
            {
                tree.addNode("expressions", "identifier");
                tree.addNode("identifier", current_token->value);
            }
            else
            {
                tree.addNode("expressions", "number");
                tree.addNode("number", current_token->value);
            }
            ++current_token;
            if (current_token != tokens.end() && std::find(operators.begin(), operators.end(), current_token->value) != operators.end()) {
                tree.addNode("expressions", "operator");
                tree.addNode("operator", current_token->value);
                ++current_token;
            }
        }
    }
    void visualizeTree(Node* node)
    {
        for (auto& child : node->childrenNodes)
        {
            std::cout << child->token_name << " - ";
        }
        std::cout << "\n";
        for (auto& child : node->childrenNodes)
        {
            visualizeTree(child);
        }
    }

public:
    ParseTree getTree()
    {
        return this->tree;
    }
};

std::vector<Token> tokenize(std::string code, std::string token_regex) {
    std::vector<Token> tokens;
    std::regex regex(token_regex);
    std::sregex_iterator it(code.begin(), code.end(), regex), end;
    while (it != end) {
        std::string token = it->str();
        std::string token_type;
        if (std::find(keywords.begin(), keywords.end(), token) != keywords.end()) {
            token_type = token + " (reserved word)";
        }
        else if (std::find(datatypes.begin(), datatypes.end(), token) != datatypes.end()) {
            token_type = "DATATYPE";
        }
        else if (std::regex_match(token, std::regex(identifier))) {
            token_type = "IDENTIFIER";
        }
        else if (std::regex_match(token, std::regex(number))) {
            token_type = "NUMBER";
        }
        else if (std::regex_match(token, std::regex(semicolon))) {
            token_type = "SEMI-COLON";
        }
        else if (std::regex_match(token, std::regex(comment))) {
            token_type = "COMMENT";
        }
        else if (std::find(operators.begin(), operators.end(), token) != operators.end()) {
            token_type = "OPERATOR";
        }
        else if (std::find(parentheses.begin(), parentheses.end(), token) != parentheses.end()) {
            token_type = "PARENTHESES";
        }
        else {
            if (token == " ") {
                ++it;
                continue;
            }
            token_type = "UNKNOWN";
        }
        tokens.push_back(Token(token_type, token));
        ++it;
    }
    return tokens;
}