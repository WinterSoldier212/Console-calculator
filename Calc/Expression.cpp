#include "Expression.h"

struct Node {
	size_t val{ 0 };
	Node* left = nullptr;
	Node* right = nullptr;
};

size_t get_next_operator(vector<Token> tokens, size_t floor, size_t ceil) {
	size_t count_lp = 0;
	for (size_t i = ceil; i >= floor; --i) {
		if (tokens[i - 1].type == TokenType::RP) ++count_lp;
		if (tokens[i - 1].type == TokenType::LP) --count_lp;

		if (count_lp == 0 && tokens[i - 1].type == TokenType::Plus) {
			return i;
		}
	}
	count_lp = 0;
	for (size_t i = ceil; i >= floor; --i) {
		if (tokens[i - 1].type == TokenType::RP) ++count_lp;
		if (tokens[i - 1].type == TokenType::LP) --count_lp;

		if (count_lp == 0 && tokens[i - 1].type == TokenType::Minus) {
			return i;
		}
	}
	count_lp = 0;
	for (size_t i = ceil; i >= floor; --i) {
		if (tokens[i - 1].type == TokenType::RP) ++count_lp;
		if (tokens[i - 1].type == TokenType::LP) --count_lp;

		if ((count_lp == 0) && ((tokens[i - 1].type == TokenType::Mul) || (tokens[i - 1].type == TokenType::Div))) {
			return i;
		}
	}
	count_lp = 0;
	for (size_t i = ceil; i >= floor; --i) {
		if (tokens[i - 1].type == TokenType::RP) ++count_lp;
		if (tokens[i - 1].type == TokenType::LP) --count_lp;

		if ((count_lp == 0) && ((tokens[i - 1].type == TokenType::Dec) || (tokens[i - 1].type == TokenType::Inc))) {
			return i;
		}
	}
	return 0;
}
	
Node* get_tree(vector<Token> tokens, size_t floor, size_t ceil) {
	if (tokens[floor - 1].type == TokenType::LP && tokens[ceil - 1].type == TokenType::RP) {
		floor++;
		ceil--;
	}
	if (floor == ceil) {
		return new Node{ floor };
	}

	Node* node = new Node;
	size_t cur_operator = get_next_operator(tokens, floor, ceil);
	
	if (cur_operator == 0) throw exception("Error: Incorrectly used operator!");

	if (tokens[cur_operator - 1].type == TokenType::Inc || tokens[cur_operator - 1].type == TokenType::Dec) {
		node->val = cur_operator;
		node->right = get_tree(tokens, cur_operator + 1, ceil);
	} else {
		node->val = cur_operator;
		node->left = get_tree(tokens, floor, cur_operator - 1);
		node->right = get_tree(tokens, cur_operator + 1, ceil);
	}
	return node;
}

long double calculate_expression(vector<Token> tokens, Node* node) {
	if (!node->left && !node->right) {
		return stod(tokens[node->val - 1].value.value());
	}

	long double left_val{};
	long double right_val = calculate_expression(tokens, node->right);
	if (tokens[node->val - 1].type == TokenType::Inc) {
		return right_val + 1;
	}
	else if (tokens[node->val - 1].type == TokenType::Dec) {
		return right_val - 1;
	}
	else {
		left_val = calculate_expression(tokens, node->left);
	}
	
	switch (tokens[node->val - 1].type)
	{
	case TokenType::Plus:
		return left_val + right_val;
	case TokenType::Minus:
		return left_val - right_val;
	case TokenType::Mul:
		return left_val * right_val;
	case TokenType::Div:
		return left_val / right_val;
	default:
		throw exception("Error: Operator has an unknown type!");
	}
}

long double calc_expr(vector<Token> tokens) {
	auto node = get_tree(tokens, 1, tokens.size());

	return calculate_expression(tokens, node);
}