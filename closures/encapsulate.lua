inspect = require("inspect/inspect")

function newAccount(balance)
	local account = {}

	-- closure to add amount to balance
	account.deposit = function(amount)
		balance = balance + amount
		return balance
	end

	-- closure to deduct amount to balance
	account.withdraw = function(amount)
		balance = balance - amount
		return balance
	end

	-- closure to get updated balance
	account.getBalance = function()
		return balance
	end

	return account
end

-- create an account, with balance 100
account = newAccount(100)

-- add 50 to the balance and print the updated balance as 150
print(account.deposit(50))

-- get updated balance 150
-- balance is not accessible via any other means
print(account.getBalance())

print(inspect(account))
