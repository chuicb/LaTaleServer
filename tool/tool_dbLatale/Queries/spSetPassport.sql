CREATE Procedure dbo.spSetPassport
	@uid int,
	@passport int
AS

	update tblUser_Test set (passport=@passport) where uid=@uid

GO

GRANT EXEC ON dbo.spLogin TO PUBLIC

GO
