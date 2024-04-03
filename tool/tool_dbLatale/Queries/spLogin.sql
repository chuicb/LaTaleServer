CREATE Procedure dbo.spLogin
	@id varchar(20),
	@pw varchar(20),
	@uid int output
AS

	Insert into tblUser_Test (id,pw) values(@id,@pw)
	select @uid=uid from tblUser_Test where id=@id and pw = @pw
	
	print 'uid= '
	select @uid 

GO

GRANT EXEC ON dbo.spLogin TO PUBLIC

GO
